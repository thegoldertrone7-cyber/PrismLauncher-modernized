#include <QTest>

#include <logs/LogDiagnoser.h>

class LogDiagnoserTest : public QObject {
    Q_OBJECT
   private slots:
    void recognises_data()
    {
        QTest::addColumn<QString>("line");
        QTest::addColumn<QString>("id");
        QTest::addColumn<QString>("inTitle");

        QTest::newRow("old java") << "java.lang.UnsupportedClassVersionError: a/B has been compiled by a more recent version of the Java "
                                     "Runtime (class file version 65.0), this version only recognizes up to 61.0"
                                  << "wrong-java-class-version" << "Java 21";
        QTest::newRow("memory") << "java.lang.OutOfMemoryError: Java heap space" << "out-of-memory" << "memory";
        QTest::newRow("jvm arg") << "Unrecognized VM option 'UseFoo'" << "bad-jvm-argument" << "UseFoo";
        QTest::newRow("fabric") << " - Mod 'Sodium Extra' (sodium-extra) 0.5.4 requires any version of sodium, which is missing!"
                                << "fabric-missing-dependency" << "sodium";
        QTest::newRow("forge") << "\tMod ID: 'jei', Requested by: 'jeresources', Expected range: '[15,)', Actual version: '[MISSING]'"
                               << "forge-missing-dependency" << "jei";
        QTest::newRow("mixin") << "Mixin apply for mod create failed create.mixins.json:Foo" << "mixin-failure" << "create";
        QTest::newRow("gpu") << "# C  [nvoglv64.dll+0x123456]" << "native-gpu-crash" << "nvoglv64.dll";
        QTest::newRow("disk") << "java.io.IOException: No space left on device" << "disk-full" << "disk";
    }

    void recognises()
    {
        QFETCH(QString, line);
        QFETCH(QString, id);
        QFETCH(QString, inTitle);
        const auto found = LogDiagnoser::analyze("start\n" + line + "\nend");
        QCOMPARE(found.size(), 1);
        QCOMPARE(found[0].id, id);
        QCOMPARE(found[0].line, 2);
        QVERIFY2(found[0].title.contains(inTitle), qPrintable(found[0].title));
        QVERIFY(!found[0].fixes.isEmpty());
    }

    void cleanLogIsNotBlamed()
    {
        const QString log = "[Render thread/INFO]: Setting user: Steve\n[Server thread/INFO]: Stopping server";
        QVERIFY(LogDiagnoser::analyze(log).isEmpty());
        QCOMPARE(LogDiagnoser::firstErrorLine(log, nullptr), 0);
    }

    void unknownErrorIsQuotedAndEscaped()
    {
        const QString html = LogDiagnoser::toHtml("ok\njava.lang.IllegalStateException: <boom>");
        QVERIFY(html.contains("No known problem"));
        QVERIFY(html.contains("&lt;boom&gt;"));
    }

    void repeatsAreReportedOnce()
    {
        QCOMPARE(LogDiagnoser::analyze("java.lang.OutOfMemoryError\njava.lang.OutOfMemoryError").size(), 1);
    }
};

QTEST_GUILESS_MAIN(LogDiagnoserTest)

#include "LogDiagnoser_test.moc"
