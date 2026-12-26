// SPDX-License-Identifier: GPL-3.0-only
#include "LogDiagnoser.h"

#include <QCoreApplication>
#include <QRegularExpression>
#include <functional>

namespace LogDiagnoser {
namespace {

QString tr(const char* text)
{
    return QCoreApplication::translate("LogDiagnoser", text);
}

struct Rule {
    const char* id;
    const char* pattern;
    std::function<void(const QRegularExpressionMatch&, Diagnosis&)> describe;
};

/// Java class file version -> Java release (52 is Java 8, 61 is Java 17, ...)
int javaFromClassVersion(const QString& classVersion)
{
    return classVersion.section('.', 0, 0).toInt() - 44;
}

const QList<Rule>& rules()
{
    static const QList<Rule> s_rules{
        { "wrong-java-class-version", R"(UnsupportedClassVersionError.*?class file version (\d+(?:\.\d+)?))",
          [](const auto& m, Diagnosis& d) {
              const int needed = javaFromClassVersion(m.captured(1));
              d.title = tr("Java is too old: this needs Java %1 or newer").arg(needed);
              d.explanation = tr("The game or a mod was built for Java %1, but an older Java is running it.").arg(needed);
              d.fixes = { tr("Right-click the instance, choose Edit, then Settings, then Java."),
                          tr("Select a Java %1 installation (or let the launcher download one).").arg(needed),
                          tr("Launch again.") };
          } },
        { "incompatible-java", R"(This instance is not compatible with Java version (\d+)|Incompatible Java major version)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("The selected Java version does not match this Minecraft version");
              d.explanation = tr("The launcher stopped before starting the game. The log lines next to this one list the accepted versions.");
              d.fixes = { tr("Edit the instance, open Settings, then Java."),
                          tr("Pick one of the accepted Java versions, or enable automatic Java selection.") };
          } },
        { "java-too-new",
          R"(ClassCastException.*AppClassLoader.*URLClassLoader|Unable to make .* accessible: module java\.base does not)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("Java is too new for this Minecraft or mod loader version");
              d.explanation = tr("Old versions of Forge and some old mods only work on Java 8.");
              d.fixes = { tr("Edit the instance, open Settings, then Java, and select Java 8."),
                          tr("If this is a modern Minecraft version, update the mod named further down the error instead.") };
          } },
        { "bad-jvm-argument", R"(Unrecognized (?:VM )?option:? '?([^'\s]+)'?)",
          [](const auto& m, Diagnosis& d) {
              d.title = tr("Java does not understand the argument \"%1\"").arg(m.captured(1));
              d.explanation = tr("A custom Java argument is not supported by the selected Java version.");
              d.fixes = { tr("Edit the instance, open Settings, then Java."),
                          tr("Remove \"%1\" from the JVM arguments (also check the global Java settings).").arg(m.captured(1)) };
          } },
        { "heap-reserve",
          R"(Could not reserve (?:enough space|space) for .*object heap|Invalid maximum heap size|There is insufficient memory for the Java Runtime)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("Java could not get the memory it asked for");
              d.explanation = tr("The maximum memory is higher than your computer (or a 32-bit Java) can provide.");
              d.fixes = { tr("Lower the maximum memory in the instance's Java settings."),
                          tr("Make sure you use a 64-bit Java."), tr("Close other large programs.") };
          } },
        { "out-of-memory", R"(java\.lang\.OutOfMemoryError(?::\s*(.+))?)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("The game ran out of memory");
              d.explanation = tr("Minecraft needed more memory than the instance allows.");
              d.fixes = { tr("Edit the instance, open Settings, then Java."),
                          tr("Raise the maximum memory (4096-8192 MiB suits most modpacks, but leave some for your system)."),
                          tr("If it still happens, lower the render distance or remove heavy mods.") };
          } },
        { "fabric-missing-dependency",
          R"(Mod '([^']+)' \(([\w.-]+)\) \S+ requires (.+?) of (?:mod )?'?([\w .-]+?)'?(?: \([\w.-]+\))?, (?:which is missing|but only the wrong version))",
          [](const auto& m, Diagnosis& d) {
              d.title = tr("\"%1\" needs \"%2\", which is missing or the wrong version").arg(m.captured(1), m.captured(4));
              d.explanation = tr("It requires %1 of %2.").arg(m.captured(3), m.captured(4));
              d.fixes = { tr("Edit the instance, open Mods, then Download mods."),
                          tr("Install %1 (%2) for your Minecraft version.").arg(m.captured(4), m.captured(3)),
                          tr("Or disable \"%1\".").arg(m.captured(1)) };
          } },
        { "forge-missing-dependency",
          R"(Mod ID: '([^']+)', Requested by: '([^']+)', Expected range: '([^']+)', Actual version: '([^']+)')",
          [](const auto& m, Diagnosis& d) {
              const bool missing = m.captured(4) == "[MISSING]";
              d.title = missing ? tr("Missing mod \"%1\" (required by \"%2\")").arg(m.captured(1), m.captured(2))
                                : tr("Wrong version of \"%1\" for \"%2\"").arg(m.captured(1), m.captured(2));
              d.explanation = tr("Required version range: %1. Installed: %2.").arg(m.captured(3), m.captured(4));
              d.fixes = { tr("Edit the instance, open Mods, then Download mods."),
                          tr("Install a version of \"%1\" inside the range %2.").arg(m.captured(1), m.captured(3)),
                          tr("Or disable \"%1\".").arg(m.captured(2)) };
          } },
        { "duplicate-mods", R"(DuplicateModsFoundException|Found duplicate mods|Found a duplicate mod|Duplicate mandatory mod)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("The same mod is installed twice");
              d.explanation = tr("Two files provide the same mod. The lines next to this one name them.");
              d.fixes = { tr("Edit the instance and open Mods."), tr("Sort by name and remove or disable the older copy.") };
          } },
        { "mixin-failure", R"(Mixin apply (?:for mod (\S+) )?failed (\S+)|MixinApplyError|InvalidMixinException)",
          [](const auto& m, Diagnosis& d) {
              const QString mod = m.captured(1);
              d.title = mod.isEmpty() ? tr("A mod failed to patch the game (mixin error)")
                                      : tr("The mod \"%1\" failed to patch the game").arg(mod);
              d.explanation = tr("That mod is usually built for another Minecraft version, or clashes with another mod.");
              d.fixes = { mod.isEmpty() ? tr("Find the mod or \"*.mixins.json\" name in this line and update that mod.")
                                        : tr("Update \"%1\" to a build for your exact Minecraft version.").arg(mod),
                          tr("If it is current, disable it and launch again to confirm."),
                          tr("Report the log to the mod's author.") };
          } },
        { "class-not-found", R"(java\.lang\.(?:NoSuchMethodError|NoSuchFieldError|NoClassDefFoundError): (\S+))",
          [](const auto& m, Diagnosis& d) {
              d.title = tr("A mod expects code that is not there");
              d.explanation =
                  tr("Missing: %1. This normally means a mod or library is missing or built for a different version.").arg(m.captured(1));
              d.fixes = { tr("Update all mods (Edit, then Mods, then Check for updates)."),
                          tr("Check that every mod matches your Minecraft version and mod loader."),
                          tr("Disable recently added mods one at a time.") };
          } },
        { "graphics-driver",
          R"(Pixel format not accelerated|GLFW error 65542|GLFW error 65543|The driver does not appear to support OpenGL|Failed to create (?:the )?(?:GLFW )?window)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("The graphics driver cannot provide the OpenGL version Minecraft needs");
              d.explanation = tr("The game window could not be created.");
              d.fixes = { tr("Install the latest driver from your GPU maker (not only from Windows Update)."),
                          tr("On laptops, make Java use the dedicated GPU."),
                          tr("Very old GPUs may only run older Minecraft versions.") };
          } },
        { "native-gpu-crash", R"(# C\s+\[((?:nvoglv|atio|ig\d+icd|libnvidia|radeonsi)[^\]\s+]*))",
          [](const auto& m, Diagnosis& d) {
              d.title = tr("The graphics driver crashed (%1)").arg(m.captured(1));
              d.explanation = tr("The crash happened inside the driver, not in Java.");
              d.fixes = { tr("Update (or cleanly reinstall) the graphics driver."), tr("Turn off shaders and overlays."),
                          tr("Disable rendering mods to see whether one triggers it.") };
          } },
        { "corrupt-jar", R"(java\.util\.zip\.ZipException|Invalid or corrupt jarfile (\S+)|zip END header not found)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("A downloaded file is damaged");
              d.explanation = tr("A .jar or .zip file could not be opened.");
              d.fixes = { tr("If the line names a mod, delete it and download it again."),
                          tr("Otherwise use Help, then Clear Metadata Cache, and launch again.") };
          } },
        { "bad-config", R"((?:ParsingException|ConfigLoadingException|Failed loading config file)\b.*)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("A config file is broken");
              d.explanation = tr("A mod could not read its settings file.");
              d.fixes = { tr("Open the instance folder, then config."),
                          tr("Move the file named in the error somewhere else; the mod will recreate it.") };
          } },
        { "disk-full", R"(No space left on device|There is not enough space on the disk)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("The disk is full");
              d.explanation = tr("Files could not be written.");
              d.fixes = { tr("Free up space on the drive that holds your instances."), tr("Launch again.") };
          } },
        { "invalid-session", R"(Invalid session|Failed to verify username|InvalidCredentialsException)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("Your Minecraft login is no longer valid");
              d.explanation = tr("Servers rejected the current session.");
              d.fixes = { tr("Open Accounts, then Manage Accounts."), tr("Refresh the account, or remove it and sign in again."),
                          tr("Restart the game.") };
          } },
        { "missing-libraries", R"(Required libraries are missing)",
          [](const auto&, Diagnosis& d) {
              d.title = tr("Game files are missing");
              d.explanation = tr("Some libraries were never downloaded, so the game cannot start offline.");
              d.fixes = { tr("Connect to the internet."), tr("Launch once in online mode so the files download.") };
          } },
    };
    return s_rules;
}

}  // namespace

QList<Diagnosis> analyze(const QString& log)
{
    QList<Diagnosis> found;
    const auto lines = QStringView(log).split(u'\n');

    static const QList<QRegularExpression> s_patterns = [] {
        QList<QRegularExpression> out;
        for (const auto& rule : rules()) {
            out.append(QRegularExpression(QString::fromLatin1(rule.pattern)));
        }
        return out;
    }();

    QStringList seen;
    for (qsizetype i = 0; i < lines.size(); ++i) {
        // very long lines (classpath dumps) are cut to keep the regexes fast
        const QString line = lines[i].left(4000).toString();
        for (qsizetype r = 0; r < rules().size(); ++r) {
            const auto match = s_patterns[r].match(line);
            if (!match.hasMatch()) {
                continue;
            }
            Diagnosis diagnosis;
            diagnosis.id = QString::fromLatin1(rules()[r].id);
            rules()[r].describe(match, diagnosis);
            // report each distinct problem once, but every distinct missing dependency
            const QString key = diagnosis.id + '|' + diagnosis.title;
            if (seen.contains(key)) {
                continue;
            }
            seen.append(key);
            diagnosis.line = static_cast<int>(i) + 1;
            diagnosis.evidence = line.trimmed().left(300);
            found.append(diagnosis);
        }
    }
    return found;
}

int firstErrorLine(const QString& log, QString* text)
{
    static const QRegularExpression s_error(R"(Caused by: |Exception in thread|\b[\w.]+(?:Exception|Error): |/(?:ERROR|FATAL)\])");
    const auto lines = QStringView(log).split(u'\n');
    for (qsizetype i = 0; i < lines.size(); ++i) {
        const QString line = lines[i].left(4000).toString();
        if (s_error.match(line).hasMatch()) {
            if (text) {
                *text = line.trimmed().left(300);
            }
            return static_cast<int>(i) + 1;
        }
    }
    return 0;
}

QString toHtml(const QString& log)
{
    const auto found = analyze(log);
    QString html;
    for (const auto& d : found) {
        html += QString("<h3>%1</h3><p>%2</p><p><b>%3</b></p><ol>")
                    .arg(d.title.toHtmlEscaped(), d.explanation.toHtmlEscaped(), tr("How to fix it:"));
        for (const auto& fix : d.fixes) {
            html += "<li>" + fix.toHtmlEscaped() + "</li>";
        }
        html += QString("</ol><p>%1<br><code>%2</code></p>")
                    .arg(tr("Found on line %1:").arg(d.line), d.evidence.toHtmlEscaped());
    }
    if (!found.isEmpty()) {
        return html;
    }

    QString text;
    const int line = firstErrorLine(log, &text);
    html = "<h3>" + tr("No known problem was recognised") + "</h3>";
    if (line > 0) {
        html += QString("<p>%1<br><code>%2</code></p>").arg(tr("The first error is on line %1:").arg(line), text.toHtmlEscaped());
        html += "<p>" + tr("Disable recently added mods, launch again, and if it still fails use Upload and share the link when asking for help.") +
                "</p>";
    } else {
        html += "<p>" + tr("The log contains no error lines.") + "</p>";
    }
    return html;
}

}  // namespace LogDiagnoser
