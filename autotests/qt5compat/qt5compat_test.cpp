/*
    SPDX-FileCopyrightText: 2026 Georgios Kouros
    SPDX-License-Identifier: GPL-2.0-or-later
*/
#include "../../part/ai/provider.h"
#include "../../part/ai/session.h"
#include <QTest>

using namespace OkulAIr;

class Qt5CompatibilityTest : public QObject
{
    Q_OBJECT
private Q_SLOTS:
    void sessionRoundTrip()
    {
        Session original;
        original.ensureWorkspaces();
        original.append(QStringLiteral("user"), QStringLiteral("A question"));
        Session decoded;
        QString error;
        QVERIFY2(Session::decode(original.encode(), &decoded, &error), qPrintable(error));
        QCOMPARE(decoded.messages.size(), 1);
        QCOMPARE(decoded.messages.first().toObject().value(QStringLiteral("content")).toString(), QStringLiteral("A question"));
        QCOMPARE(decoded.activeWorkspace, QStringLiteral("main"));
        QVERIFY(!Session::decode(QStringLiteral("invalid"), &decoded, &error));
    }

    void splitEventStream()
    {
        EventStream stream(Protocol::Compatible);
        stream.feed("data: {\"choices\":[{\"delta\":{\"content\":\"Hello\"}}]}\r\n\r");
        QVERIFY(stream.text.isEmpty());
        stream.feed("\ndata: [DONE]\n\n");
        QCOMPARE(stream.text, QStringLiteral("Hello"));
        QVERIFY(stream.error.isEmpty());
        QVERIFY(stream.complete);
    }
};

QTEST_GUILESS_MAIN(Qt5CompatibilityTest)
#include "qt5compat_test.moc"
