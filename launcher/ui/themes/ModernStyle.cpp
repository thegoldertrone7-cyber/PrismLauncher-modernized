// SPDX-License-Identifier: GPL-3.0-only
#include "ModernStyle.h"

#include <rainbow.h>

namespace ModernStyle {

QString styleSheet(const QPalette& palette)
{
    const QColor window = palette.color(QPalette::Active, QPalette::Window);
    const QColor text = palette.color(QPalette::Active, QPalette::WindowText);
    const QColor base = palette.color(QPalette::Active, QPalette::Base);
    const QColor button = palette.color(QPalette::Active, QPalette::Button);
    const QColor accent = palette.color(QPalette::Active, QPalette::Highlight);

    QString css = R"(
QToolBar { border: none; spacing: 4px; padding: 6px; background: @window; }
QToolBar::separator { background: @border; width: 1px; height: 1px; margin: 5px; }
QToolBar QToolButton { border: 1px solid transparent; border-radius: 8px; padding: 6px 10px; }
QToolBar QToolButton:hover { background: @hover; }
QToolBar QToolButton:pressed, QToolBar QToolButton:checked { background: @pressed; }
QToolBar#instanceToolBar QToolButton { padding: 5px 10px; min-height: 18px; }
QToolBar QToolButton[popupMode="1"] { padding-right: 24px; }
QToolButton::menu-button { border: none; border-radius: 8px; width: 18px; }
QStatusBar { background: @window; border-top: 1px solid @border; }
QStatusBar::item { border: none; }

QPushButton { background: @button; border: 1px solid @border; border-radius: 8px; padding: 6px 14px; min-height: 18px; }
QPushButton:hover { background: @hover; border-color: @accent; }
QPushButton:pressed, QPushButton:checked { background: @pressed; }
QPushButton:default { border-color: @accent; }
QPushButton:focus { border-color: @accent; }
QPushButton:disabled { background: @window; border-color: @border; }

QLineEdit, QPlainTextEdit, QTextEdit, QTextBrowser {
    background: @base; border: 1px solid @border; border-radius: 8px; padding: 4px; selection-background-color: @accent; }
QLineEdit:focus, QPlainTextEdit:focus, QTextEdit:focus { border-color: @accent; }
#nameLabel QLineEdit, #nameLabel QTextEdit, #nameLabel QPlainTextEdit { padding: 0; }
QComboBox { background: @button; border: 1px solid @border; border-radius: 8px; padding: 4px 10px; min-height: 20px; }
QComboBox:hover, QComboBox:focus { border-color: @accent; }
QComboBox QAbstractItemView { background: @base; border: 1px solid @border; selection-background-color: @pressed; }

QMenuBar { background: @window; }
QMenuBar::item { padding: 5px 10px; border-radius: 6px; background: transparent; }
QMenuBar::item:selected { background: @hover; }
QMenu { background: @base; border: 1px solid @border; padding: 5px; }
QMenu::item { padding: 6px 28px; border-radius: 6px; }
QMenu::item:selected { background: @pressed; }
QMenu::separator { height: 1px; background: @border; margin: 4px 8px; }
QToolTip { background: @base; color: @text; border: 1px solid @border; padding: 5px; }

QTabWidget::pane { border: 1px solid @border; border-radius: 8px; }
QTabBar::tab { background: transparent; padding: 7px 14px; margin: 2px; border-radius: 8px; }
QTabBar::tab:hover { background: @hover; }
QTabBar::tab:selected { background: @pressed; border-bottom: 2px solid @accent; }

QTreeView, QListView, QTableView { background: @base; border: 1px solid @border; border-radius: 8px; }
QListView::item { padding: 3px; border-radius: 6px; }
QListView::item:selected, QTreeView::item:selected { background: @pressed; color: @text; }
QHeaderView::section { background: @window; border: none; border-bottom: 1px solid @border; padding: 6px 8px; }

/* Fusion's unchecked outline vanishes on dark palettes; checked boxes keep the native tick */
QCheckBox::indicator:unchecked, QAbstractItemView::indicator:unchecked, QGroupBox::indicator:unchecked {
    width: 12px; height: 12px; background: @base; border: 1px solid @outline; border-radius: 4px; }
QRadioButton::indicator:unchecked { width: 12px; height: 12px; background: @base; border: 1px solid @outline; border-radius: 7px; }
QCheckBox::indicator:unchecked:hover, QRadioButton::indicator:unchecked:hover { border-color: @accent; }

QGroupBox { border: 1px solid @border; border-radius: 10px; margin-top: 14px; padding-top: 8px; }
QGroupBox::title { subcontrol-origin: margin; left: 10px; padding: 0 4px; }

QScrollBar:vertical { background: transparent; width: 10px; margin: 2px; }
QScrollBar:horizontal { background: transparent; height: 10px; margin: 2px; }
QScrollBar::handle { background: @handle; border-radius: 3px; min-height: 28px; min-width: 28px; }
QScrollBar::handle:hover { background: @accent; }
QScrollBar::add-line, QScrollBar::sub-line { width: 0; height: 0; }
QScrollBar::add-page, QScrollBar::sub-page { background: transparent; }

QProgressBar { background: @base; border: 1px solid @border; border-radius: 7px; text-align: center; }
QProgressBar::chunk { background: @pressed; border-radius: 6px; }
QSlider::groove:horizontal { height: 4px; background: @border; border-radius: 2px; }
QSlider::handle:horizontal { background: @accent; width: 14px; margin: -5px 0; border-radius: 7px; }
)";

    auto mix = [](const QColor& from, const QColor& to, qreal amount) { return Rainbow::mix(from, to, amount).name(); };
    // longest names first is not required: no token is a prefix of another
    css.replace("@window", window.name());
    css.replace("@text", text.name());
    css.replace("@base", base.name());
    css.replace("@button", button.name());
    css.replace("@accent", accent.name());
    css.replace("@border", mix(window, text, 0.16));
    css.replace("@outline", mix(window, text, 0.50));
    css.replace("@handle", mix(window, text, 0.28));
    css.replace("@hover", mix(button, text, 0.08));
    css.replace("@pressed", mix(button, accent, 0.30));
    return css;
}

}  // namespace ModernStyle
