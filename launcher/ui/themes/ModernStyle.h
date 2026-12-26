// SPDX-License-Identifier: GPL-3.0-only
#pragma once

#include <QPalette>
#include <QString>

namespace ModernStyle {
/// Flat, rounded stylesheet built from a palette, applied on top of Fusion.
QString styleSheet(const QPalette& palette);
}  // namespace ModernStyle
