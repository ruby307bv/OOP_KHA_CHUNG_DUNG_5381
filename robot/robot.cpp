#include "robot.h"

#include <stdexcept>
#include <utility>

#include "ability.h"
#include "item.h"
#include "status.h"

Robot::Robot(const std::string& name, Team team, int max_health,
		int max_energy, int attack_power, int heal_power,
		int experience_for_first_rank, int speed, int vision_range)
		: name_(name),
			team_(team),
			rank_(1),
			health_(max_health),
			energy_(max_energy),
			attack_power_(attack_power),
			heal_power_(heal_power),
			experience_(experience_for_first_rank, kExperienceGrowthPercent),
			movement_(speed),
			vision_range_(vision_range),
			pending_rank_rewards_(0) {
	if (name.empty()) {
		throw std::invalid_argument("Robot name must not be empty");
	}
	ValidatePositive(attack_power, "Power must be positive");
	ValidatePositive(heal_power, "Power must be positive");
	ValidatePositive(vision_range, "Vision range must be positive");
}

const std::string& Robot::name() const {
	return name_;
}

Team Robot::team() const {
	return team_;
}

int Robot::rank() const {
	return rank_;
}

const BoundedValue& Robot::health() const {
	return health_;
}

const BoundedValue& Robot::energy() const {
	return energy_;
}

int Robot::attack_power() const {
	return attack_power_ + statuses_.AttackBonus();
}

int Robot::heal_power() const {
	return heal_power_;
}

int Robot::base_attack_power() const {
	return attack_power_;
}

const Experience& Robot::experience() const {
	return experience_;
}

int Robot::speed() const {
	return movement_.maximum();
}

int Robot::vision_range() const {
	return vision_range_;
}

const BoundedValue& Robot::movement() const {
	return movement_;
}

const AbilitySet& Robot::abilities() const {
	return abilities_;
}

const StatusList& Robot::statuses() const {
	return statuses_;
}

const Inventory* Robot::inventory() const {
	return inventory_.has_value() ? &*inventory_ : nullptr;
}

int Robot::pending_rank_rewards() const {
	return pending_rank_rewards_;
}

bool Robot::IsAlive() const {
	return !health_.IsEmpty();
}

bool Robot::IsAllyOf(const Robot& other) const {
	return team_ == other.team_;
}

InteractionResult Robot::InteractWith(Robot& other) {
	if (&other == this) {
		throw std::invalid_argument("A robot cannot interact with itself");
	}
	if (!IsAlive()) {
		return InteractionResult::kActorDestroyed;
	}
	if (!other.IsAlive()) {
		return InteractionResult::kTargetDestroyed;
	}
	if (energy_.current() < kInteractionEnergyCost) {
		return InteractionResult::kNotEnoughEnergy;
	}
	return IsAllyOf(other) ? Heal(other) : Attack(other);
}

int Robot::TakeDamage(int amount) {
	if (amount < 0) {
		throw std::invalid_argument("Damage must not be negative");
	}
	return health_.Decrease(statuses_.AbsorbDamage(amount));
}

int Robot::RestoreHealth(int amount) {
	if (!IsAlive()) {
		return 0;
	}
	return health_.Increase(amount);
}

int Robot::RestoreEnergy(int amount) {
	if (!IsAlive()) {
		return 0;
	}
	return energy_.Increase(amount);
}

void Robot::SpendEnergy(int amount) {
	if (amount > energy_.current()) {
		throw std::logic_error("Not enough energy");
	}
	energy_.Decrease(amount);
}

void Robot::GainExperience(int amount) {
	if (!IsAlive()) {
		return;
	}
	const int ranks_gained = experience_.Add(amount);
	for (int i = 0; i < ranks_gained; ++i) {
		RankUp();
	}
}

bool Robot::IsSlowed() const {
	return statuses_.BlocksMovement();
}

bool Robot::CanMove() const {
	return IsAlive() && !movement_.IsEmpty() && !IsSlowed();
}

void Robot::SpendMovement(int cost) {
	movement_.Decrease(cost);
}

void Robot::StopMovement() {
	movement_.Decrease(movement_.current());
}

void Robot::ResetMovement() {
	movement_.Fill();
}

void Robot::LearnAbility(std::unique_ptr<Ability> ability) {
	abilities_.Add(std::move(ability));
}

void Robot::UpgradeAbility(int index) {
	abilities_.Upgrade(index);
}

void Robot::ClaimRankReward() {
	if (pending_rank_rewards_ == 0) {
		throw std::logic_error("There is no rank reward to claim");
	}
	--pending_rank_rewards_;
}

bool Robot::ConsumeAbilityBlock() {
	return statuses_.ConsumeAbilityBlock();
}

void Robot::ApplyStatus(const Status& status) {
	if (!IsAlive()) {
		return;
	}
	std::unique_ptr<Status> copy = status.Clone();
	copy->OnApplied(*this);
	if (copy->IsExpired()) {
		return;
	}
	statuses_.RemoveExpired();
	statuses_.Add(std::move(copy));
}

void Robot::ProcessTurnEnd() {
	if (IsAlive()) {
		statuses_.ProcessTurnEnd(*this);
	}
}

void Robot::PrepareForNextLevel(bool keep_statuses) {
	energy_.Fill();
	movement_.Fill();
	if (!keep_statuses) {
		statuses_ = StatusList();
	}
}

void Robot::RestoreRank(int rank, int experience, int experience_required,
		int pending_rank_rewards) {
	if (rank < 1 || pending_rank_rewards < 0 || pending_rank_rewards >= rank) {
		throw std::invalid_argument("Saved rank is invalid");
	}
	experience_.Restore(experience, experience_required);
	rank_ = rank;
	pending_rank_rewards_ = pending_rank_rewards;
}

void Robot::GiveInventory() {
	if (!inventory_.has_value()) {
		inventory_.emplace();
	}
}

void Robot::PickUpItem(const Item& item) {
	if (inventory_.has_value()) {
		inventory_->Add(item);
	}
}

bool Robot::UseItem(int index) {
	if (!IsAlive() || !inventory_.has_value() || index < 0 ||
			index >= inventory_->size()) {
		return false;
	}
	const std::unique_ptr<Item> item = inventory_->Take(index);
	item->Use(*this);
	return true;
}

void Robot::SetMaxHealth(int max_health) {
	health_.SetMaximum(max_health);
}

void Robot::SetMaxEnergy(int max_energy) {
	energy_.SetMaximum(max_energy);
}

void Robot::SetAttackPower(int attack_power) {
	ValidatePositive(attack_power, "Power must be positive");
	attack_power_ = attack_power;
}

void Robot::SetHealPower(int heal_power) {
	ValidatePositive(heal_power, "Power must be positive");
	heal_power_ = heal_power;
}

InteractionResult Robot::Attack(Robot& enemy) {
	energy_.Decrease(kInteractionEnergyCost);
	GainExperience(enemy.TakeDamage(attack_power()));
	return InteractionResult::kAttacked;
}

InteractionResult Robot::Heal(Robot& ally) {
	if (ally.health().IsFull()) {
		return InteractionResult::kTargetAtFullHealth;
	}
	energy_.Decrease(kInteractionEnergyCost);
	GainExperience(ally.RestoreHealth(heal_power_));
	return InteractionResult::kHealed;
}

void Robot::RankUp() {
	++rank_;
	health_.SetMaximum(health_.maximum() + kMaxHealthPerRank);
	health_.Fill();
	energy_.SetMaximum(energy_.maximum() + kMaxEnergyPerRank);
	energy_.Fill();
	attack_power_ += kAttackPowerPerRank;
	heal_power_ += kHealPowerPerRank;
	++pending_rank_rewards_;
}

void Robot::ValidatePositive(int value, const char* message) const {
	if (value <= 0) {
		throw std::invalid_argument(message);
	}
}
