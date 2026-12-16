#include "robot_codec.h"

#include <iomanip>
#include <stdexcept>

#include "ability.h"
#include "ability_set.h"
#include "inventory.h"
#include "item.h"
#include "robot.h"
#include "status_kind.h"
#include "team.h"
#include "token_reader.h"

void RobotCodec::Write(const Robot& robot, std::ostream& stream) const {
	stream << "robot " << std::quoted(robot.name()) << ' '
			<< static_cast<int>(robot.team()) << ' ' << robot.rank() << ' '
			<< robot.experience().current() << ' '
			<< robot.experience().required_for_next_rank() << ' '
			<< robot.pending_rank_rewards() << ' '
			<< robot.health().current() << ' ' << robot.health().maximum() << ' '
			<< robot.energy().current() << ' ' << robot.energy().maximum() << ' '
			<< robot.base_attack_power() << ' ' << robot.heal_power() << ' '
			<< robot.speed() << ' ' << robot.movement().current() << ' '
			<< robot.vision_range() << '\n';
	WriteAbilities(robot, stream);
	stream << "statuses ";
	status_codec_.WriteRobotStatuses(robot.statuses(), stream);
	stream << '\n';
	WriteInventory(robot, stream);
}

Robot RobotCodec::Read(TokenReader& reader) const {
	reader.Expect("robot");
	const std::string name = reader.ReadQuoted();
	const Team team = reader.ReadInt(0, 1) == 0 ? Team::kRed : Team::kBlue;
	const int rank = reader.ReadInt(1, kMaxValue);
	const int experience = reader.ReadInt(0, kMaxValue);
	const int experience_required = reader.ReadInt(1, kMaxValue);
	const int pending_rewards = reader.ReadInt(0, kMaxValue);
	const int health = reader.ReadInt(1, kMaxValue);
	const int max_health = reader.ReadInt(health, kMaxValue);
	const int energy = reader.ReadInt(0, kMaxValue);
	const int max_energy = reader.ReadInt(energy, kMaxValue);
	const int attack = reader.ReadInt(1, kMaxValue);
	const int heal = reader.ReadInt(1, kMaxValue);
	const int speed = reader.ReadInt(1, kMaxValue);
	const int movement_left = reader.ReadInt(0, speed);
	const int vision = reader.ReadInt(1, kMaxValue);

	Robot robot(name, team, max_health, max_energy, attack, heal,
			experience_required, speed, vision);
	robot.RestoreRank(rank, experience, experience_required, pending_rewards);
	robot.TakeDamage(max_health - health);
	robot.SpendEnergy(max_energy - energy);
	robot.SpendMovement(speed - movement_left);
	ReadAbilities(reader, robot);
	ReadStatuses(reader, robot);
	ReadInventory(reader, robot);
	return robot;
}

void RobotCodec::WriteAbilities(const Robot& robot,
		std::ostream& stream) const {
	const AbilitySet& abilities = robot.abilities();
	stream << "abilities " << abilities.size();
	for (int index = 0; index < abilities.size(); ++index) {
		stream << ' ' << static_cast<int>(abilities.At(index).Kind()) << ' '
				<< abilities.UpgradeLevel(index);
	}
	stream << '\n';
}

void RobotCodec::WriteInventory(const Robot& robot,
		std::ostream& stream) const {
	const Inventory* inventory = robot.inventory();
	if (inventory == nullptr) {
		stream << "inventory 0\n";
		return;
	}
	stream << "inventory 1 " << inventory->size();
	for (int index = 0; index < inventory->size(); ++index) {
		stream << ' ' << item_catalog_.NameOf(inventory->At(index).Kind());
	}
	stream << '\n';
}

void RobotCodec::ReadAbilities(TokenReader& reader, Robot& robot) const {
	reader.Expect("abilities");
	const int kind_count = static_cast<int>(ability_catalog_.AllKinds().size());
	const int count = reader.ReadInt(0, kind_count);
	for (int index = 0; index < count; ++index) {
		const AbilityKind kind =
				static_cast<AbilityKind>(reader.ReadInt(0, kind_count - 1));
		const int upgrades = reader.ReadInt(0, kMaxUpgrades);
		robot.LearnAbility(ability_catalog_.Create(kind));
		for (int upgrade = 0; upgrade < upgrades; ++upgrade) {
			robot.UpgradeAbility(index);
		}
	}
}

void RobotCodec::ReadStatuses(TokenReader& reader, Robot& robot) const {
	reader.Expect("statuses");
	const int count = reader.ReadInt(0, kMaxListSize);
	for (int index = 0; index < count; ++index) {
		const std::unique_ptr<Status> status = status_codec_.Read(reader);
		if (status->Kind() == StatusKind::kItemPickup) {
			throw std::runtime_error("a robot cannot carry an item status");
		}
		robot.ApplyStatus(*status);
	}
}

void RobotCodec::ReadInventory(TokenReader& reader, Robot& robot) const {
	reader.Expect("inventory");
	if (!reader.ReadFlag()) {
		return;
	}
	robot.GiveInventory();
	const int count = reader.ReadInt(0, kMaxListSize);
	for (int index = 0; index < count; ++index) {
		const std::string name = reader.ReadWord();
		const std::optional<ItemKind> kind = item_catalog_.KindNamed(name);
		if (!kind.has_value()) {
			throw std::runtime_error("unknown item '" + name + "'");
		}
		robot.PickUpItem(*item_catalog_.Create(*kind));
	}
}
