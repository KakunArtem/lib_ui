// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#pragma once

#include "base/basic_types.h"
#include "ui/effects/animations.h"

#include <crl/crl_time.h>
#include <rpl/producer.h>

namespace Ui {

void SetAdvancedMotion(bool enabled);
[[nodiscard]] bool AdvancedMotion();
[[nodiscard]] rpl::producer<bool> AdvancedMotionValue();

void SetSoftToastRise(int rise);
[[nodiscard]] int SoftToastRise();

inline constexpr auto kSpringResponse = 28.;

struct SpringValue {
	float64 value = 0.;
	float64 velocity = 0.;
	float64 target = 0.;

	void retarget(float64 to, float64 response = kSpringResponse);
	void advance(float64 seconds, float64 response = kSpringResponse);
	[[nodiscard]] bool settled(
		float64 precision,
		float64 response = kSpringResponse) const;
};

[[nodiscard]] float64 SpringStep(crl::time elapsed);

class Spring final {
public:
	explicit Spring(
		Fn<void()> updated,
		float64 response = kSpringResponse,
		float64 precision = 0.5);
	Spring(const Spring &other) = delete;
	Spring &operator=(const Spring &other) = delete;

	void set(float64 value);
	void moveTo(float64 target);
	void finish();

	[[nodiscard]] float64 value() const;
	[[nodiscard]] float64 target() const;
	[[nodiscard]] bool animating() const;

private:
	bool step(crl::time now);
	void land();

	const Fn<void()> _updated;
	const float64 _response = 0.;
	const float64 _precision = 0.;
	Animations::Basic _animation;
	SpringValue _state;
	crl::time _last = 0;
	crl::time _started = 0;

};

} // namespace Ui
