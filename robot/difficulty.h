#ifndef ROBOT_LAB_DIFFICULTY_H_
#define ROBOT_LAB_DIFFICULTY_H_

#include <string>
#include <vector>

#include "difficulty_level.h"
#include "difficulty_modifier.h"

class Robot;

class Difficulty {
public:
	Difficulty(DifficultyLevel level, unsigned int seed);

	Difficulty(DifficultyLevel level,
			const std::vector<DifficultyModifier>& modifiers);

	DifficultyLevel level() const;
	const std::vector<DifficultyModifier>& modifiers() const;
	bool Has(DifficultyModifier modifier) const;

	void Strengthen(Robot& enemy) const;

	int ExtraFactoryCount() const;

	std::string LevelName() const;
	std::string ModifierName(DifficultyModifier modifier) const;
	std::vector<DifficultyModifier> AllModifiers() const;

private:
	static constexpr int kPercentBase = 100;

	int ModifierCount() const;
	int EnemyStrengthPercent() const;
	int Scale(int value) const;
	void AddModifier(DifficultyModifier modifier);

	DifficultyLevel level_;
	std::vector<DifficultyModifier> modifiers_;
};

#endif
