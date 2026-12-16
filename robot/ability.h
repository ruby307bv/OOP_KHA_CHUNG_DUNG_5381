#ifndef ROBOT_LAB_ABILITY_H_
#define ROBOT_LAB_ABILITY_H_

#include <memory>
#include <string>

#include "ability_kind.h"
#include "ability_result.h"

class AbilityContext;

class Ability {
public:
	virtual ~Ability() = 0;

	virtual AbilityKind Kind() const = 0;

	virtual std::string Describe() const = 0;

	virtual int EnergyCost() const = 0;

	virtual int Range() const = 0;

	virtual bool NeedsTarget() const = 0;

	virtual AbilityResult Use(AbilityContext& context) const = 0;

	virtual void Upgrade() = 0;

	virtual std::unique_ptr<Ability> Clone() const = 0;
};

inline Ability::~Ability() = default;

#endif
