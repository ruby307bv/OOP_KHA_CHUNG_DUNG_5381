#ifndef ROBOT_LAB_DIFFICULTY_MODIFIER_H_
#define ROBOT_LAB_DIFFICULTY_MODIFIER_H_

enum class DifficultyModifier {
	kOneAbilityPerTurn,
	kRandomStatusEachTurn,
	kStatusesKeptBetweenLevels,
	kNoAbilityUpgrades
};

#endif
