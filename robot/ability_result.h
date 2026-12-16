#ifndef ROBOT_LAB_ABILITY_RESULT_H_
#define ROBOT_LAB_ABILITY_RESULT_H_

enum class AbilityResult {
	kUsed,
	kUnknownAbility,
	kOverloaded,
	kNotEnoughEnergy,
	kMissingTarget,
	kOutOfRange,
	kInvalidTarget,
	kNoTargets,
	kUserDestroyed,
	kTurnLimitReached
};

#endif
