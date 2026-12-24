// This file is part of Desktop App Toolkit,
// a set of libraries for developing nice desktop applications.
//
// For license and copyright information please follow this link:
// https://github.com/desktop-app/legal/blob/master/LEGAL
//
#pragma once

#include "ui/effects/soft_motion.h"

class QWheelEvent;

namespace Ui {

extern const char kOptionSmoothWheel[];

[[nodiscard]] bool SmoothWheel();
[[nodiscard]] bool IsWheelNotch(not_null<QWheelEvent*> e);

class WheelFlight final {
public:
	WheelFlight(
		Fn<int()> position,
		Fn<int(int)> clamp,
		Fn<void(int)> apply);

	void add(int delta);
	void land();
	void stop();
	[[nodiscard]] int left() const;

private:
	void step();

	const Fn<int()> _position;
	const Fn<int(int)> _clamp;
	const Fn<void(int)> _apply;
	Spring _spring;
	int _applied = 0;
	bool _shifted = false;

};

} // namespace Ui
