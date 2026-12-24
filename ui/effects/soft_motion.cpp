// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#include "ui/effects/soft_motion.h"

#include "ui/effects/animation_value.h"

#include <rpl/variable.h>

#include <algorithm>
#include <cmath>

namespace Ui {
namespace {

constexpr auto kSpringMaxStep = crl::time(20); // One late frame must not eat the movement.
constexpr auto kSpringMaxDuration = crl::time(1000);

rpl::variable<bool> Advanced = false;
auto ToastRise = 0;

} // namespace

void SetAdvancedMotion(bool enabled) {
	Advanced = enabled;
}

bool AdvancedMotion() {
	return Advanced.current();
}

rpl::producer<bool> AdvancedMotionValue() {
	return Advanced.value();
}

void SetSoftToastRise(int rise) {
	ToastRise = rise;
}

int SoftToastRise() {
	return ToastRise;
}

void SpringValue::retarget(float64 to, float64 response) {
	target = to;
	const auto x = value - target;
	const auto limit = response * std::abs(x);
	if (x == 0.) {
		velocity = 0.;
	} else if ((x > 0.) ? (velocity < -limit) : (velocity > limit)) {
		velocity = (x > 0.) ? -limit : limit;
	}
}

void SpringValue::advance(float64 seconds, float64 response) {
	const auto x = value - target;
	const auto c = velocity + response * x;
	const auto decay = std::exp(-response * seconds);
	const auto next = (x + c * seconds) * decay;
	velocity = (c - response * (x + c * seconds)) * decay;
	value = ((x > 0.) == (next > 0.)) ? (target + next) : target;
	if (value == target) {
		velocity = 0.;
	}
}

bool SpringValue::settled(float64 precision, float64 response) const {
	return (std::abs(value - target) < precision)
		&& (std::abs(velocity) < precision * response);
}

float64 SpringStep(crl::time elapsed) {
	return std::clamp(elapsed, crl::time(), kSpringMaxStep)
		/ (1000. * anim::SlowMultiplier());
}

Spring::Spring(Fn<void()> updated, float64 response, float64 precision)
: _updated(std::move(updated))
, _response(response)
, _precision(precision)
, _animation([=](crl::time now) { return step(now); }) {
}

void Spring::set(float64 value) {
	_animation.stop();
	_state = { .value = value, .target = value };
}

void Spring::moveTo(float64 target) {
	_state.retarget(target, _response);
	if (!AdvancedMotion() || _state.settled(_precision, _response)) {
		finish();
		return;
	}
	_started = crl::now();
	if (!_animation.animating()) {
		_last = _started;
		_animation.start();
	}
}

void Spring::finish() {
	const auto changed = _animation.animating()
		|| (_state.value != _state.target);
	land();
	if (changed) {
		if (const auto onstack = _updated) {
			onstack();
		}
	}
}

float64 Spring::value() const {
	return _state.value;
}

float64 Spring::target() const {
	return _state.target;
}

bool Spring::animating() const {
	return _animation.animating();
}

bool Spring::step(crl::time now) {
	_state.advance(SpringStep(now - _last), _response);
	_last = now;
	const auto limit = kSpringMaxDuration * anim::SlowMultiplier();
	const auto done = !AdvancedMotion()
		|| _state.settled(_precision, _response)
		|| (now - _started >= limit);
	if (done) {
		land();
	}
	if (const auto onstack = _updated) {
		onstack();
	}
	return !done;
}

void Spring::land() {
	_animation.stop();
	_state.value = _state.target;
	_state.velocity = 0.;
}

} // namespace Ui
