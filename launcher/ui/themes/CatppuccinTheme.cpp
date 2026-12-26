// SPDX-License-Identifier: GPL-3.0-only
#include "CatppuccinTheme.h"

#include <QCoreApplication>
#include <array>

#include "Application.h"
#include "settings/SettingsObject.h"

namespace {
constexpr int AccentCount = 14;
constexpr int DefaultAccent = 3;  // mauve

const std::array<const char*, AccentCount> s_accentNames{ QT_TRANSLATE_NOOP("Catppuccin", "Rosewater"), QT_TRANSLATE_NOOP("Catppuccin", "Flamingo"), QT_TRANSLATE_NOOP("Catppuccin", "Pink"), QT_TRANSLATE_NOOP("Catppuccin", "Mauve"), QT_TRANSLATE_NOOP("Catppuccin", "Red"), QT_TRANSLATE_NOOP("Catppuccin", "Maroon"), QT_TRANSLATE_NOOP("Catppuccin", "Peach"), QT_TRANSLATE_NOOP("Catppuccin", "Yellow"), QT_TRANSLATE_NOOP("Catppuccin", "Green"), QT_TRANSLATE_NOOP("Catppuccin", "Teal"), QT_TRANSLATE_NOOP("Catppuccin", "Sky"), QT_TRANSLATE_NOOP("Catppuccin", "Sapphire"), QT_TRANSLATE_NOOP("Catppuccin", "Blue"), QT_TRANSLATE_NOOP("Catppuccin", "Lavender") };

constexpr QRgb s_accents[4][AccentCount] = {
    { 0xdc8a78, 0xdd7878, 0xea76cb, 0x8839ef, 0xd20f39, 0xe64553, 0xfe640b, 0xdf8e1d, 0x40a02b, 0x179299, 0x04a5e5, 0x209fb5, 0x1e66f5, 0x7287fd },
    { 0xf2d5cf, 0xeebebe, 0xf4b8e4, 0xca9ee6, 0xe78284, 0xea999c, 0xef9f76, 0xe5c890, 0xa6d189, 0x81c8be, 0x99d1db, 0x85c1dc, 0x8caaee, 0xbabbf1 },
    { 0xf4dbd6, 0xf0c6c6, 0xf5bde6, 0xc6a0f6, 0xed8796, 0xee99a0, 0xf5a97f, 0xeed49f, 0xa6da95, 0x8bd5ca, 0x91d7e3, 0x7dc4e4, 0x8aadf4, 0xb7bdf8 },
    { 0xf5e0dc, 0xf2cdcd, 0xf5c2e7, 0xcba6f7, 0xf38ba8, 0xeba0ac, 0xfab387, 0xf9e2af, 0xa6e3a1, 0x94e2d5, 0x89dceb, 0x74c7ec, 0x89b4fa, 0xb4befe },
};

struct Neutrals {
    QRgb text, subtext, overlay, surface, base, mantle, crust;
};

constexpr Neutrals s_neutrals[4] = {
    { 0x4c4f69, 0x6c6f85, 0x9ca0b0, 0xccd0da, 0xeff1f5, 0xe6e9ef, 0xdce0e8 },
    { 0xc6d0f5, 0xa5adce, 0x737994, 0x414559, 0x303446, 0x292c3c, 0x232634 },
    { 0xcad3f5, 0xa5adcb, 0x6e738d, 0x363a4f, 0x24273a, 0x1e2030, 0x181926 },
    { 0xcdd6f4, 0xa6adc8, 0x6c7086, 0x313244, 0x1e1e2e, 0x181825, 0x11111b },
};
}  // namespace

QStringList CatppuccinTheme::accentIds()
{
    QStringList ids;
    for (const auto* name : s_accentNames) {
        ids << QString::fromLatin1(name).toLower();
    }
    return ids;
}

QString CatppuccinTheme::accentName(const QString& id)
{
    const auto index = accentIds().indexOf(id);
    return QCoreApplication::translate("Catppuccin", s_accentNames[index < 0 ? DefaultAccent : index]);
}

QColor CatppuccinTheme::accentColor(Flavor flavor, const QString& id)
{
    const auto index = accentIds().indexOf(id);
    return QColor::fromRgb(s_accents[static_cast<int>(flavor)][index < 0 ? DefaultAccent : index]);
}

QString CatppuccinTheme::selectedAccent()
{
    return APPLICATION->settings()->get("CatppuccinAccent").toString();
}

QString CatppuccinTheme::id()
{
    static const std::array<const char*, 4> ids{ "catppuccin-latte", "catppuccin-frappe", "catppuccin-macchiato", "catppuccin-mocha" };
    return ids[static_cast<int>(m_flavor)];
}

QString CatppuccinTheme::name()
{
    static const std::array<const char*, 4> names{ "Catppuccin Latte", "Catppuccin Frapp\u00e9", "Catppuccin Macchiato",
                                                   "Catppuccin Mocha" };
    return QString::fromUtf8(names[static_cast<int>(m_flavor)]);
}

QColor CatppuccinTheme::fadeColor()
{
    return QColor::fromRgb(s_neutrals[static_cast<int>(m_flavor)].base);
}

QPalette CatppuccinTheme::colorScheme()
{
    const auto& n = s_neutrals[static_cast<int>(m_flavor)];
    const QColor accent = accentColor(m_flavor, selectedAccent());
    auto color = [](QRgb rgb) { return QColor::fromRgb(rgb); };

    QPalette p;
    p.setColor(QPalette::Window, color(n.base));
    p.setColor(QPalette::WindowText, color(n.text));
    p.setColor(QPalette::Base, color(n.mantle));
    p.setColor(QPalette::AlternateBase, color(n.base));
    p.setColor(QPalette::ToolTipBase, color(n.crust));
    p.setColor(QPalette::ToolTipText, color(n.text));
    p.setColor(QPalette::Text, color(n.text));
    p.setColor(QPalette::PlaceholderText, color(n.overlay));
    p.setColor(QPalette::Button, color(n.surface));
    p.setColor(QPalette::ButtonText, color(n.text));
    p.setColor(QPalette::BrightText, accentColor(m_flavor, "red"));
    p.setColor(QPalette::Link, accentColor(m_flavor, "blue"));
    p.setColor(QPalette::Highlight, accent);
    p.setColor(QPalette::HighlightedText, color(n.crust));
    p.setColor(QPalette::Light, color(n.surface).lighter(115));
    p.setColor(QPalette::Midlight, color(n.surface));
    p.setColor(QPalette::Mid, color(n.mantle));
    p.setColor(QPalette::Dark, color(n.crust));
    p.setColor(QPalette::Shadow, color(n.crust));
    return fadeInactive(p, fadeAmount(), fadeColor());
}

LogColors CatppuccinTheme::logColorScheme()
{
    LogColors colors;
    colors.foreground[MessageLevel::Launcher] = accentColor(m_flavor, "mauve");
    colors.foreground[MessageLevel::Debug] = accentColor(m_flavor, "green");
    colors.foreground[MessageLevel::Warning] = accentColor(m_flavor, "yellow");
    colors.foreground[MessageLevel::Error] = accentColor(m_flavor, "red");
    colors.foreground[MessageLevel::Fatal] = accentColor(m_flavor, "red");
    colors.background[MessageLevel::Fatal] = QColor::fromRgb(s_neutrals[static_cast<int>(m_flavor)].crust);
    return colors;
}
