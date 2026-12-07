/*
    SPDX-FileCopyrightText: 2026 Georgios Kouros
    SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "core/document.h"
#include "part/ai/session.h"
#include "part/ai/sessionstore.h"
#include "settings_core.h"
#include <KPluginFactory>
#include <KPluginMetaData>
#include <KParts/ReadWritePart>
#include <QApplication>
#include <QMainWindow>
#include <QMimeDatabase>
#include <QPlainTextEdit>
#include <QTemporaryDir>
#include <QTextBrowser>
#include <QTextDocument>
#include <QTextFrame>
#include <QToolButton>
#include <QTest>

static QColor cardColor(QTextFrame *frame)
{
    const auto color = frame->frameFormat().property(QTextFormat::UserProperty + 2);
    if (color.isValid()) return color.value<QColor>();
    for (auto *child : frame->childFrames()) {
        const auto found = cardColor(child);
        if (found.isValid()) return found;
    }
    return {};
}

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 2) return 1;
    Okular::SettingsCore::instance(QStringLiteral("okulair-qt5-theme-test"));
    QTemporaryDir directory;
    if (!directory.isValid()) return 2;
    const QString saved = directory.filePath(QStringLiteral("session.pdf"));
    {
        const QString path = QString::fromLocal8Bit(argv[1]);
        Okular::Document document(nullptr);
        if (document.openDocument(path, QUrl::fromLocalFile(path), QMimeDatabase().mimeTypeForFile(path)) != Okular::Document::OpenSuccess) return 3;
        OkulAIr::Session session;
        session.append(QStringLiteral("user"), QStringLiteral("Theme test message"));
        QString error;
        if (!OkulAIr::SessionStore::write(&document, session, &error) || !document.saveChanges(saved, &error)) return 4;
    }
    QMainWindow host;
    const auto factory = KPluginFactory::loadFactory(KPluginMetaData(QStringLiteral("okularpart")));
    if (!factory) return 5;
    auto *part = factory.plugin->create<KParts::ReadWritePart>(&host);
    if (!part || !part->openUrl(QUrl::fromLocalFile(saved))) return 6;
    auto *history = part->widget()->findChild<QTextBrowser *>(QStringLiteral("aiHistory"));
    if (!history || !history->toPlainText().contains(QStringLiteral("Theme test message"))) return 7;
    auto *composer = part->widget()->findChild<QPlainTextEdit *>(QStringLiteral("aiQuestion"));
    auto *scopeBar = part->widget()->findChild<QWidget *>(QStringLiteral("aiScopeBar"));
    if (!composer || !scopeBar) return 10;
    QPalette light = history->palette();
    light.setColor(QPalette::Base, QColor("#ffffff"));
    light.setColor(QPalette::Text, QColor("#111111"));
    light.setColor(QPalette::Highlight, QColor("#4285f4"));
    app.setPalette(light);
    QTest::qWait(30);
    const auto lightCard = cardColor(history->document()->rootFrame());
    QPalette dark = light;
    dark.setColor(QPalette::Base, QColor("#222222"));
    dark.setColor(QPalette::Text, QColor("#eeeeee"));
    dark.setColor(QPalette::Window, QColor("#2a2e32"));
    dark.setColor(QPalette::WindowText, QColor("#eeeeee"));
    dark.setColor(QPalette::Button, QColor("#2a2e32"));
    dark.setColor(QPalette::ButtonText, QColor("#eeeeee"));
    app.setPalette(dark);
    QTest::qWait(30);
    const auto darkCard = cardColor(history->document()->rootFrame());
    if (!lightCard.isValid() || !darkCard.isValid() || lightCard == darkCard) return 8;
    if (!history->toPlainText().contains(QStringLiteral("Theme test message"))) return 9;
    if (composer->palette().color(QPalette::Base) != dark.color(QPalette::Base)
        || composer->palette().color(QPalette::Text) != dark.color(QPalette::Text)) return 11;
    for (const auto *button : scopeBar->findChildren<QToolButton *>()) {
        if (button->palette().color(QPalette::ButtonText) != dark.color(QPalette::ButtonText)) return 12;
    }
    delete part;
    return 0;
}
