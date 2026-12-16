#include "cell_status_generator.h"

#include <stdexcept>

#include "burn_status.h"
#include "cell.h"
#include "game_field.h"
#include "item_pickup_status.h"
#include "overload_status.h"
#include "random_generator.h"
#include "shield_status.h"
#include "slow_status.h"

CellStatusGenerator::CellStatusGenerator(int one_status_percent,
		int two_statuses_percent)
		: one_status_percent_(one_status_percent),
			two_statuses_percent_(two_statuses_percent) {
	if (one_status_percent < 0 || two_statuses_percent < 0 ||
			one_status_percent + two_statuses_percent > kPercentTotal) {
		throw std::invalid_argument("Status percentages are out of range");
	}
}

void CellStatusGenerator::Populate(GameField& field,
		RandomGenerator& random) const {
	const int kind_count = static_cast<int>(kCellStatusKinds.size());
	for (int row = 0; row < field.height(); ++row) {
		for (int column = 0; column < field.width(); ++column) {
			if (!field.CellAt(column, row).IsPassable()) {
				continue;
			}
			const int count = RollStatusCount(random);
			if (count == 0) {
				continue;
			}
			const int first = random.NextInt(0, kind_count - 1);
			field.AddCellStatus(column, row,
					*CreateStatus(kCellStatusKinds[first], random));
			if (count == 2) {
				const int second =
						(first + random.NextInt(1, kind_count - 1)) % kind_count;
				field.AddCellStatus(column, row,
						*CreateStatus(kCellStatusKinds[second], random));
			}
		}
	}
}

std::unique_ptr<Status> CellStatusGenerator::CreateRandomEffect(
		RandomGenerator& random) const {
	const int kind_count = static_cast<int>(kEffectKinds.size());
	return CreateStatus(kEffectKinds[random.NextInt(0, kind_count - 1)], random);
}

std::unique_ptr<Status> CellStatusGenerator::CreateStatus(StatusKind kind,
		RandomGenerator& random) const {
	switch (kind) {
		case StatusKind::kSlow:
			return std::make_unique<SlowStatus>(kSlowTurns);
		case StatusKind::kOverload:
			return std::make_unique<OverloadStatus>();
		case StatusKind::kBurn:
			return std::make_unique<BurnStatus>(kBurnTurns, kBurnDamage);
		case StatusKind::kShield:
			return std::make_unique<ShieldStatus>(kShieldAmount);
		case StatusKind::kItemPickup: {
			const std::vector<ItemKind> items = item_catalog_.AllKinds();
			const int last = static_cast<int>(items.size()) - 1;
			return CreateItemPickup(items[random.NextInt(0, last)]);
		}
		case StatusKind::kAttackBoost:
			break;
	}
	throw std::invalid_argument("This status cannot be placed on a cell");
}

std::unique_ptr<Status> CellStatusGenerator::CreateItemPickup(
		ItemKind kind) const {
	return std::make_unique<ItemPickupStatus>(*item_catalog_.Create(kind));
}

int CellStatusGenerator::RollStatusCount(RandomGenerator& random) const {
	const int roll = random.NextInt(1, kPercentTotal);
	if (roll <= two_statuses_percent_) {
		return 2;
	}
	if (roll <= two_statuses_percent_ + one_status_percent_) {
		return 1;
	}
	return 0;
}
