// SPDX-License-Identifier: GPL-3.0-only
#include "Animations.h"

#include <QEvent>
#include <QPainter>
#include <QPropertyAnimation>
#include <QVariantAnimation>
#include <QWidget>

#include "Application.h"
#include "settings/SettingsObject.h"

namespace Animations {

bool enabled()
{
    auto* app = qobject_cast<Application*>(QCoreApplication::instance());
    return app && app->settings() && app->settings()->get("UIAnimations").toBool();
}

namespace {
class Overlay : public QWidget {
   public:
    Overlay(QWidget* parent, QPixmap pixmap) : QWidget(parent), m_pixmap(std::move(pixmap))
    {
        setAttribute(Qt::WA_TransparentForMouseEvents);
        setAttribute(Qt::WA_NoSystemBackground);
    }
    qreal opacity = 1.0;

   protected:
    void paintEvent(QPaintEvent*) override
    {
        QPainter painter(this);
        painter.setOpacity(opacity);
        painter.drawPixmap(0, 0, m_pixmap);
    }

   private:
    QPixmap m_pixmap;
};
}  // namespace

void fadeOut(QWidget* parent, const QPixmap& before, const QRect& area, const QPoint& slide, int msec)
{
    if (!enabled() || !parent || before.isNull()) {
        return;
    }
    auto* overlay = new Overlay(parent, before);
    overlay->setGeometry(area);
    overlay->show();
    overlay->raise();

    auto* animation = new QVariantAnimation(overlay);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->setDuration(msec);
    animation->setEasingCurve(QEasingCurve::OutCubic);
    QObject::connect(animation, &QVariantAnimation::valueChanged, overlay, [overlay, area, slide](const QVariant& value) {
        const qreal t = value.toReal();
        overlay->opacity = 1.0 - t;
        overlay->move(area.topLeft() + slide * t);
        overlay->update();
    });
    QObject::connect(animation, &QVariantAnimation::finished, overlay, &QObject::deleteLater);
    animation->start();
}

void slide(QWidget* parent, const QPixmap& before, const QPixmap& after, const QRect& area, int direction, int msec)
{
    if (!enabled() || !parent || before.isNull() || after.isNull()) {
        return;
    }
    // a second page change replaces the running transition
    delete parent->findChild<QWidget*>("pageTransition", Qt::FindDirectChildrenOnly);

    class Pages : public QWidget {
       public:
        using QWidget::QWidget;
        QPixmap from, to;
        qreal t = 0;
        int direction = 1;

       protected:
        void paintEvent(QPaintEvent*) override
        {
            QPainter painter(this);
            painter.setRenderHint(QPainter::SmoothPixmapTransform);
            painter.fillRect(rect(), palette().window());
            // the old page drifts away more slowly than the new one arrives
            painter.setOpacity(1.0 - t);
            painter.drawPixmap(QPointF(0, -direction * height() * 0.12 * t), from);
            painter.setOpacity(qMin(1.0, t * 1.6));
            painter.drawPixmap(QPointF(0, direction * height() * 0.22 * (1.0 - t)), to);
        }
    };

    auto* overlay = new Pages(parent);
    overlay->setObjectName("pageTransition");
    overlay->setAttribute(Qt::WA_TransparentForMouseEvents);
    overlay->from = before;
    overlay->to = after;
    overlay->direction = direction;
    overlay->setGeometry(area);
    overlay->show();
    overlay->raise();

    auto* animation = new QVariantAnimation(overlay);
    animation->setStartValue(0.0);
    animation->setEndValue(1.0);
    animation->setDuration(msec);
    animation->setEasingCurve(QEasingCurve::OutQuint);
    QObject::connect(animation, &QVariantAnimation::valueChanged, overlay, [overlay](const QVariant& value) {
        overlay->t = value.toReal();
        overlay->update();
    });
    QObject::connect(animation, &QVariantAnimation::finished, overlay, &QObject::deleteLater);
    animation->start();
}

void expand(QWidget* widget, int height)
{
    widget->setMaximumHeight(height);
    widget->show();
    if (!enabled()) {
        return;
    }
    auto* animation = new QPropertyAnimation(widget, "maximumHeight", widget);
    animation->setStartValue(0);
    animation->setEndValue(height);
    animation->setDuration(300);
    animation->setEasingCurve(QEasingCurve::OutCubic);
    animation->start(QAbstractAnimation::DeleteWhenStopped);
}

bool WindowFader::eventFilter(QObject* watched, QEvent* event)
{
    if (event->type() != QEvent::Show || !watched->isWidgetType() || !enabled()) {
        return false;
    }
    auto* widget = static_cast<QWidget*>(watched);
    const auto type = widget->windowType();
    const bool menu = type == Qt::Popup && widget->inherits("QMenu");
    if (!widget->isWindow() || !(type == Qt::Window || type == Qt::Dialog || menu)) {
        return false;
    }

    auto* fade = new QPropertyAnimation(widget, "windowOpacity", widget);
    fade->setStartValue(0.0);
    fade->setEndValue(1.0);
    fade->setDuration(menu ? 120 : 220);
    fade->setEasingCurve(QEasingCurve::OutCubic);
    fade->start(QAbstractAnimation::DeleteWhenStopped);

    // dialogs also rise into place (compositors that forbid moving windows just ignore this)
    if (type == Qt::Dialog && !widget->isMaximized()) {
        const QPoint end = widget->pos();
        auto* rise = new QPropertyAnimation(widget, "pos", widget);
        rise->setStartValue(end + QPoint(0, 26));
        rise->setEndValue(end);
        rise->setDuration(360);
        QEasingCurve spring(QEasingCurve::OutBack);
        spring.setOvershoot(1.2);
        rise->setEasingCurve(spring);
        rise->start(QAbstractAnimation::DeleteWhenStopped);
    }
    return false;
}

}  // namespace Animations
