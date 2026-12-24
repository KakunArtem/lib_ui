// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "ui/widgets/wheel_flight.h"

#include "base/options.h"

#include <QtGui/QInputDevice>
#include <QtGui/QWheelEvent>

namespace Ui {
namespace {

constexpr auto kWheelResponse = 40.;
constexpr auto kWheelNotch = 120;

base::options::toggle OptionSmoothWheel({
	.id = kOptionSmoothWheel,
	.name = "Smooth mouse wheel scrolling",
	.description = "Prototype: a mouse wheel notch glides the content "
		"to its place under advanced animations.",
});

} // namespace

const char kOptionSmoothWheel[] = "smooth-wheel-scroll";

bool SmoothWheel() {
	return OptionSmoothWheel.value() && AdvancedMotion();
}

bool IsWheelNotch(not_null<QWheelEvent*> e) {
	const auto angle = e->angleDelta().y();
	return angle
		&& !(angle % kWheelNotch)
		&& !e->angleDelta().x()
		&& e->pixelDelta().isNull()
		&& (e->phase() == Qt::NoScrollPhase)
		&& (e->device()->type() != QInputDevice::DeviceType::TouchPad);
}

WheelFlight::WheelFlight(
	Fn<int()> position,
	Fn<int(int)> clamp,
	Fn<void(int)> apply)
: _position(std::move(position))
, _clamp(std::move(clamp))
, _apply(std::move(apply))
, _spring([=] { step(); }, kWheelResponse) {
}

void WheelFlight::add(int delta) {
	const auto now = _position();
	const auto target = _spring.animating()
		? (_spring.target() + (now - _applied))
		: float64(now);
	if (!_spring.animating() || now != _applied) {
		_spring.set(now);
		_applied = now;
	}
	_spring.moveTo(_clamp(int(base::SafeRound(target)) + delta));
}

void WheelFlight::stop() {
	_spring.set(_position());
}

void WheelFlight::step() {
	const auto now = _position();
	if (now != _applied) {
		const auto target = _spring.target() + (now - _applied);
		_applied = now;
		_spring.set(now);
		_spring.moveTo(_clamp(int(base::SafeRound(target))));
		return;
	}
	const auto next = int(base::SafeRound(_spring.value()));
	if (next != now) {
		_applied = next;
		_apply(next);
	}
}

} // namespace Ui
