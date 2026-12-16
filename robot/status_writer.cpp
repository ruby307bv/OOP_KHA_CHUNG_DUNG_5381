#include "status_writer.h"

#include "attack_boost_status.h"
#include "burn_status.h"
#include "item.h"
#include "item_pickup_status.h"
#include "overload_status.h"
#include "shield_status.h"
#include "slow_status.h"

StatusWriter::StatusWriter(std::ostream& stream) : stream_(stream) {
}

void StatusWriter::Visit(const SlowStatus& status) {
	stream_ << "slow " << status.remaining_turns() << ' ';
}

void StatusWriter::Visit(const OverloadStatus&) {
	stream_ << "overload ";
}

void StatusWriter::Visit(const BurnStatus& status) {
	stream_ << "burn " << status.remaining_turns() << ' '
			<< status.damage_per_turn() << ' ';
}

void StatusWriter::Visit(const ShieldStatus& status) {
	stream_ << "shield " << status.Magnitude() << ' ';
}

void StatusWriter::Visit(const AttackBoostStatus& status) {
	stream_ << "attack_boost " << status.remaining_turns() << ' '
			<< status.bonus() << ' ';
}

void StatusWriter::Visit(const ItemPickupStatus& status) {
	stream_ << "item " << item_catalog_.NameOf(status.item().Kind()) << ' ';
}
