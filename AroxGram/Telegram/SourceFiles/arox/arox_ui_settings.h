// This is the source code of AroxGram for Desktop.
//
// We do not and cannot prevent the use of our code,
// but be respectful and credit the original author.
//
// Copyright @Radolyn, 2026
#pragma once

#include <QtCore/QString>

// Runtime copy of the UI related settings. The settings object is the source
// of truth, this one only holds the values that drawing code reads.
class AroxUiSettings final {
public:
	static constexpr int kMaxAvatarCorners = 23;

	static void setMonoFont(const QString &value) {
		_monoFont() = value;
	}
	[[nodiscard]] static const QString &getMonoFont() {
		return _monoFont();
	}

	static void setWideMultiplier(double value) {
		_wideMultiplier() = value;
	}
	[[nodiscard]] static double getWideMultiplier() {
		return _wideMultiplier();
	}

	static void setMaterialSwitches(bool value) {
		_materialSwitches() = value;
	}
	[[nodiscard]] static bool getMaterialSwitches() {
		return _materialSwitches();
	}

	static void setAvatarCorners(int value) {
		_avatarCorners() = value;
	}
	[[nodiscard]] static int getAvatarCorners() {
		return _avatarCorners();
	}

private:
	static QString &_monoFont() {
		static auto result = QString();
		return result;
	}
	static double &_wideMultiplier() {
		static auto result = 1.;
		return result;
	}
	static bool &_materialSwitches() {
		static auto result = true;
		return result;
	}
	static int &_avatarCorners() {
		static auto result = kMaxAvatarCorners;
		return result;
	}
};
