#ifndef ROBOT_LAB_ROBOT_H_
#define ROBOT_LAB_ROBOT_H_

#include <memory>
#include <optional>
#include <string>

#include "ability_set.h"
#include "bounded_value.h"
#include "experience.h"
#include "interaction_result.h"
#include "inventory.h"
#include "status_list.h"
#include "team.h"

class Ability;
class Item;
class Status;

class Robot {
public:
	Robot(const std::string& name, Team team, int max_health, int max_energy,
			int attack_power, int heal_power, int experience_for_first_rank,
			int speed, int vision_range);

	const std::string& name() const;
	Team team() const;
	int rank() const;
	const BoundedValue& health() const;
	const BoundedValue& energy() const;
	int attack_power() const;
	int heal_power() const;
	int base_attack_power() const;
	const Experience& experience() const;
	int speed() const;
	int vision_range() const;
	const BoundedValue& movement() const;
	const AbilitySet& abilities() const;
	const StatusList& statuses() const;
	const Inventory* inventory() const;
	int pending_rank_rewards() const;

	bool IsAlive() const;
	bool IsAllyOf(const Robot& other) const;

	InteractionResult InteractWith(Robot& other);

	int TakeDamage(int amount);
	int RestoreHealth(int amount);
	int RestoreEnergy(int amount);
	void SpendEnergy(int amount);

	void GainExperience(int amount);

	bool IsSlowed() const;
	bool CanMove() const;
	void SpendMovement(int cost);
	void StopMovement();
	void ResetMovement();

	void LearnAbility(std::unique_ptr<Ability> ability);
	void UpgradeAbility(int index);
	void ClaimRankReward();

	bool ConsumeAbilityBlock();

	void ApplyStatus(const Status& status);

	void ProcessTurnEnd();

	void PrepareForNextLevel(bool keep_statuses);

	void RestoreRank(int rank, int experience, int experience_required,
			int pending_rank_rewards);

	void GiveInventory();
	void PickUpItem(const Item& item);
	bool UseItem(int index);

	void SetMaxHealth(int max_health);
	void SetMaxEnergy(int max_energy);
	void SetAttackPower(int attack_power);
	void SetHealPower(int heal_power);

private:
	static constexpr int kInteractionEnergyCost = 10;
	static constexpr int kExperienceGrowthPercent = 150;
	static constexpr int kMaxHealthPerRank = 20;
	static constexpr int kMaxEnergyPerRank = 10;
	static constexpr int kAttackPowerPerRank = 5;
	static constexpr int kHealPowerPerRank = 3;

	InteractionResult Attack(Robot& enemy);
	InteractionResult Heal(Robot& ally);
	void RankUp();
	void ValidatePositive(int value, const char* message) const;

	std::string name_;
	Team team_;
	int rank_;
	BoundedValue health_;
	BoundedValue energy_;
	int attack_power_;
	int heal_power_;
	Experience experience_;
	BoundedValue movement_;
	int vision_range_;
	AbilitySet abilities_;
	StatusList statuses_;
	std::optional<Inventory> inventory_;
	int pending_rank_rewards_;
};

#endif
