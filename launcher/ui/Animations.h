// SPDX-License-Identifier: GPL-3.0-only
#pragma once

#include <QObject>
#include <QPixmap>
#include <QPoint>
#include <QRect>

class QWidget;

namespace Animations {

/// false when the user turned animations off
bool enabled();

/// Lay a snapshot of the old content over @p area of @p parent and fade it away.
/// The overlay ignores the mouse and deletes itself, so the real widgets stay usable throughout.
void fadeOut(QWidget* parent, const QPixmap& before, const QRect& area, const QPoint& slide = {}, int msec = 220);

/// Page push: the old content slides out while the new one slides in behind it.
/// @p direction is +1 to move up (going further down a list), -1 for the opposite.
void slide(QWidget* parent, const QPixmap& before, const QPixmap& after, const QRect& area, int direction, int msec = 340);

/// Expands a widget from zero height to @p height.
void expand(QWidget* widget, int height);

/// Fades in dialogs and windows as they open. Install on the application.
class WindowFader : public QObject {
    Q_OBJECT
   public:
    using QObject::QObject;
    bool eventFilter(QObject* watched, QEvent* event) override;
};

}  // namespace Animations
