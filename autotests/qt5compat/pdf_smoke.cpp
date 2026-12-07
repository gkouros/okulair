/*
    SPDX-FileCopyrightText: 2026 Georgios Kouros
    SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "core/document.h"
#include "core/page.h"
#include "core/annotations.h"
#include "settings_core.h"
#include <QApplication>
#include <QMimeDatabase>
#include <QTemporaryDir>
#include <QUrl>
#include <QDebug>

int main(int argc, char **argv)
{
    QApplication app(argc, argv);
    if (argc != 2) return 1;
    const QString path = QString::fromLocal8Bit(argv[1]);
    Okular::SettingsCore::instance(QStringLiteral("okulair-qt5-smoke"));
    Okular::Document document(nullptr);
    if (document.openDocument(path, QUrl::fromLocalFile(path), QMimeDatabase().mimeTypeForFile(path)) != Okular::Document::OpenSuccess) return 2;
    if (document.pages() != 40) return 3;
    document.requestTextPage(0);
    if (document.page(0)->text().trimmed().isEmpty()) return 4;
    auto *note = new Okular::TextAnnotation;
    note->setTextType(Okular::TextAnnotation::Linked);
    note->setBoundingRectangle(Okular::NormalizedRect(0.1, 0.1, 0.2, 0.2));
    note->setContents(QStringLiteral("Qt 5 annotation round trip"));
    document.addPageAnnotation(0, note, false);
    auto *line = new Okular::LineAnnotation;
    line->setBoundingRectangle(Okular::NormalizedRect(0.2, 0.2, 0.4, 0.4));
    line->setLinePoints({Okular::NormalizedPoint(0.2, 0.2), Okular::NormalizedPoint(0.4, 0.4)});
    line->setContents(QStringLiteral("Qt 5 line round trip"));
    document.addPageAnnotation(0, line, false);
    auto *ink = new Okular::InkAnnotation;
    ink->setBoundingRectangle(Okular::NormalizedRect(0.4, 0.4, 0.7, 0.7));
    ink->setInkPaths({{Okular::NormalizedPoint(0.4, 0.4), Okular::NormalizedPoint(0.5, 0.6), Okular::NormalizedPoint(0.7, 0.7)}});
    ink->setContents(QStringLiteral("Qt 5 ink round trip"));
    document.addPageAnnotation(0, ink, false);
    QTemporaryDir output;
    if (!output.isValid()) return 5;
    const QString saved = output.filePath(QStringLiteral("annotated.pdf"));
    QString error;
    if (!document.saveChanges(saved, &error)) { qCritical() << error; return 6; }
    Okular::Document reopened(nullptr);
    if (reopened.openDocument(saved, QUrl::fromLocalFile(saved), QMimeDatabase().mimeTypeForFile(saved)) != Okular::Document::OpenSuccess) return 7;
    bool found = false, foundLine = false, foundInk = false;
    for (const auto *annotation : reopened.page(0)->annotations()) {
        if (annotation->contents() == QStringLiteral("Qt 5 annotation round trip")) found = true;
        if (annotation->contents() == QStringLiteral("Qt 5 line round trip")) {
            const auto *savedLine = dynamic_cast<const Okular::LineAnnotation *>(annotation);
            foundLine = savedLine && savedLine->linePoints().size() == 2;
        }
        if (annotation->contents() == QStringLiteral("Qt 5 ink round trip")) {
            const auto *savedInk = dynamic_cast<const Okular::InkAnnotation *>(annotation);
            foundInk = savedInk && savedInk->inkPaths().size() == 1 && savedInk->inkPaths().first().size() == 3;
        }
    }
    if (!found || !foundLine || !foundInk) return 8;
    qInfo() << "Opened" << document.pages() << "pages, extracted text and saved note, line and ink annotations";
    return 0;
}
