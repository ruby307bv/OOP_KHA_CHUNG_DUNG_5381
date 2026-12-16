#ifndef ROBOT_LAB_CELL_STATUS_GENERATOR_H_
#define ROBOT_LAB_CELL_STATUS_GENERATOR_H_

#include <array>
#include <memory>

#include "item_catalog.h"
#include "item_kind.h"
#include "status.h"
#include "status_kind.h"

class GameField;
class RandomGenerator;

class CellStatusGenerator {
public:
	static constexpr int kDefaultOneStatusPercent = 6;
	static constexpr int kDefaultTwoStatusesPercent = 1;

	CellStatusGenerator(int one_status_percent, int two_statuses_percent);

	void Populate(GameField& field, RandomGenerator& random) const;

	std::unique_ptr<Status> CreateRandomEffect(RandomGenerator& random) const;

	std::unique_ptr<Status> CreateStatus(StatusKind kind,
			RandomGenerator& random) const;

	std::unique_ptr<Status> CreateItemPickup(ItemKind kind) const;

private:
	static constexpr int kPercentTotal = 100;

	static constexpr int kSlowTurns = 1;
	static constexpr int kBurnTurns = 2;
	static constexpr int kBurnDamage = 4;
	static constexpr int kShieldAmount = 10;

	static constexpr std::array<StatusKind, 5> kCellStatusKinds = {
			StatusKind::kSlow, StatusKind::kOverload, StatusKind::kBurn,
			StatusKind::kShield, StatusKind::kItemPickup};
	static constexpr std::array<StatusKind, 4> kEffectKinds = {
			StatusKind::kSlow, StatusKind::kOverload, StatusKind::kBurn,
			StatusKind::kShield};

	int RollStatusCount(RandomGenerator& random) const;

	int one_status_percent_;
	int two_statuses_percent_;
	ItemCatalog item_catalog_;
};

#endif
