// SPDX-License-Identifier: GPL-3.0-only
#pragma once

#include <QList>
#include "ITheme.h"

/// The four official Catppuccin flavours (https://catppuccin.com), with a selectable accent colour.
class CatppuccinTheme : public ITheme {
   public:
    enum class Flavor { Latte, Frappe, Macchiato, Mocha };
    explicit CatppuccinTheme(Flavor flavor) : m_flavor(flavor) {}

    static QStringList accentIds();
    static QString accentName(const QString& id);
    /// accent colour of a flavour; unknown ids give mauve
    static QColor accentColor(Flavor flavor, const QString& id);
    static QString selectedAccent();

    QString id() override;
    QString name() override;
    QString tooltip() override { return {}; }
    bool hasStyleSheet() override { return true; }
    QString appStyleSheet() override { return {}; }
    bool usesModernStyle() const override { return true; }
    QString qtTheme() override { return "Fusion"; }
    QPalette colorScheme() override;
    QColor fadeColor() override;
    double fadeAmount() override { return 0.5; }
    LogColors logColorScheme() override;

   private:
    Flavor m_flavor;
};
