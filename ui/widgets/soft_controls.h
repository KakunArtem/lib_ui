// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#pragma once

#include "base/basic_types.h"
#include "ui/style/style_core_types.h"

#include <QtGui/QColor>
#include <QtCore/QRectF>
#include <QtGui/QPainterPath>

#include <optional>
#include <vector>

class QWidget;

namespace Ui {

struct SoftControlColors {
	QColor windowBg;
	QColor boxBg;
	QColor windowBgOver;
	QColor hover;
};

[[nodiscard]] QColor ResolveControlFill(
	const QColor &fill,
	const SoftControlColors &colors);

void SetSoftControls(bool enabled);
[[nodiscard]] bool SoftControls();
void SetSoftControlHover(QColor hover);
[[nodiscard]] QColor ControlFill(const style::color &fill);

// The corner of a button: its style's own radius, raised to the soft one
// when they are close, then the soft radius (at most half the height),
// then the toolkit fallback.
[[nodiscard]] int ResolveButtonRadius(
	int styleRadius,
	int height,
	int soft,
	int fallback);

// Zero, the default, keeps st::buttonRadius.
void SetSoftButtonRadius(int radius);
[[nodiscard]] int ButtonRadius(int styleRadius, int height);

// Zero, the default, keeps the style height of a button of a box.
void SetSoftBoxButtonHeight(int height);
[[nodiscard]] int BoxButtonHeight(int styleHeight);

struct SoftButtonTint {
	QColor rest;
	QColor over;
	QColor label;
};

// The resolver gets the label color of the button's style. It is asked on
// every paint, so it follows the palette. Without one, or when it returns
// nothing, nothing is tinted.
using SoftButtonTintResolver = Fn<std::optional<SoftButtonTint>(
	const QColor &label)>;
void SetSoftButtonTint(SoftButtonTintResolver resolver);
[[nodiscard]] std::optional<SoftButtonTint> TintForButton(
	const QColor &label);

// A BoxContent with this property set to true never shows the lines
// at the top and bottom of its scroll area.
inline constexpr auto kNoScrollShadowsProperty = "softNoScrollShadows";

// A widget that draws rounded cards behind its rows stores the card
// rectangles (in its own coordinates) and their corner radius here, so a
// row can keep its hover and ripple inside the rounded card corners.
void SetCardShapes(
	not_null<QWidget*> content,
	const std::vector<QRectF> &cards,
	float64 radius);

// The rounded hover shape, in widget coordinates, of a row that sits in
// one of those cards: a pill inset from the card's edges. Empty when the
// widget is not in a card.
[[nodiscard]] std::optional<QPainterPath> CardRowShape(
	not_null<const QWidget*> widget);

} // namespace Ui
