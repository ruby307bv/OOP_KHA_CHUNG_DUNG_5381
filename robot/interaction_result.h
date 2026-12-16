#ifndef ROBOT_LAB_INTERACTION_RESULT_H_
#define ROBOT_LAB_INTERACTION_RESULT_H_

enum class InteractionResult {
	kAttacked,
	kHealed,
	kNotEnoughEnergy,
	kActorDestroyed,
	kTargetDestroyed,
	kTargetAtFullHealth
};

#endif
