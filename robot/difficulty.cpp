#include "difficulty.h"

#include <algorithm>
#include <stdexcept>

#include "random_generator.h"
#include "robot.h"

Difficulty::Difficulty(DifficultyLevel level, unsigned int seed)
		: level_(level) {
	std::vector<DifficultyModifier> candidates = AllModifiers();
	RandomGenerator random(seed);
	for (int index = 0; index < ModifierCount(); ++index) {
		const int last = static_cast<int>(candidates.size()) - 1;
		const int chosen = random.NextInt(0, last);
		AddModifier(candidates[chosen]);
		candidates.erase(candidates.begin() + chosen);
	}
}

Difficulty::Difficulty(DifficultyLevel level,
		const std::vector<DifficultyModifier>& modifiers)
		: level_(level) {
	for (DifficultyModifier modifier : modifiers) {
		AddModifier(modifier);
	}
}

DifficultyLevel Difficulty::level() const {
	return level_;
}

const std::vector<DifficultyModifier>& Difficulty::modifiers() const {
	return modifiers_;
}

bool Difficulty::Has(DifficultyModifier modifier) const {
	return std::find(modifiers_.begin(), modifiers_.end(), modifier) !=
			modifiers_.end();
}

void Difficulty::Strengthen(Robot& enemy) const {
	enemy.SetMaxHealth(Scale(enemy.health().maximum()));
	enemy.RestoreHealth(enemy.health().maximum());
	enemy.SetAttackPower(Scale(enemy.base_attack_power()));
}

int Difficulty::ExtraFactoryCount() const {
	switch (level_) {
		case DifficultyLevel::kEasy:
			return 0;
		case DifficultyLevel::kNormal:
			return 1;
		case DifficultyLevel::kHard:
			return 2;
	}
	return 0;
}

std::string Difficulty::LevelName() const {
	switch (level_) {
		case DifficultyLevel::kEasy:
			return "Easy";
		case DifficultyLevel::kNormal:
			return "Normal";
		case DifficultyLevel::kHard:
			return "Hard";
	}
	return "";
}

std::string Difficulty::ModifierName(DifficultyModifier modifier) const {
	switch (modifier) {
		case DifficultyModifier::kOneAbilityPerTurn:
			return "one ability per turn";
		case DifficultyModifier::kRandomStatusEachTurn:
			return "random status each turn";
		case DifficultyModifier::kStatusesKeptBetweenLevels:
			return "statuses kept between levels";
		case DifficultyModifier::kNoAbilityUpgrades:
			return "no ability upgrades";
	}
	return "";
}

std::vector<DifficultyModifier> Difficulty::AllModifiers() const {
	return {DifficultyModifier::kOneAbilityPerTurn,
			DifficultyModifier::kRandomStatusEachTurn,
			DifficultyModifier::kStatusesKeptBetweenLevels,
			DifficultyModifier::kNoAbilityUpgrades};
}

int Difficulty::ModifierCount() const {
	switch (level_) {
		case DifficultyLevel::kEasy:
			return 0;
		case DifficultyLevel::kNormal:
			return 1;
		case DifficultyLevel::kHard:
			return 2;
	}
	return 0;
}

int Difficulty::EnemyStrengthPercent() const {
	switch (level_) {
		case DifficultyLevel::kEasy:
			return 75;
		case DifficultyLevel::kNormal:
			return 100;
		case DifficultyLevel::kHard:
			return 150;
	}
	return kPercentBase;
}

int Difficulty::Scale(int value) const {
	return std::max(1, value * EnemyStrengthPercent() / kPercentBase);
}

void Difficulty::AddModifier(DifficultyModifier modifier) {
	if (Has(modifier)) {
		throw std::invalid_argument("Difficulty modifier is repeated");
	}
	modifiers_.push_back(modifier);
}
