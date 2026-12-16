#include "status_codec.h"

#include <stdexcept>

#include "attack_boost_status.h"
#include "burn_status.h"
#include "item_pickup_status.h"
#include "overload_status.h"
#include "shield_status.h"
#include "slow_status.h"
#include "status_writer.h"
#include "token_reader.h"

void StatusCodec::Write(const Status& status, std::ostream& stream) const {
	StatusWriter writer(stream);
	status.Accept(writer);
}

void StatusCodec::WriteCellStatuses(const StatusList& statuses,
		std::ostream& stream) const {
	WriteMatching(statuses, true, stream);
}

void StatusCodec::WriteRobotStatuses(const StatusList& statuses,
		std::ostream& stream) const {
	WriteMatching(statuses, false, stream);
}

void StatusCodec::WriteMatching(const StatusList& statuses,
		bool include_expired, std::ostream& stream) const {
	int count = 0;
	for (int index = 0; index < statuses.size(); ++index) {
		if (include_expired || !statuses.At(index).IsExpired()) {
			++count;
		}
	}
	stream << count << ' ';
	for (int index = 0; index < statuses.size(); ++index) {
		if (include_expired || !statuses.At(index).IsExpired()) {
			Write(statuses.At(index), stream);
		}
	}
}

std::unique_ptr<Status> StatusCodec::Read(TokenReader& reader) const {
	const std::string name = reader.ReadWord();
	if (name == "slow") {
		return std::make_unique<SlowStatus>(reader.ReadInt(1, kMaxValue));
	}
	if (name == "overload") {
		return std::make_unique<OverloadStatus>();
	}
	if (name == "burn") {
		const int turns = reader.ReadInt(1, kMaxValue);
		return std::make_unique<BurnStatus>(turns, reader.ReadInt(1, kMaxValue));
	}
	if (name == "shield") {
		return std::make_unique<ShieldStatus>(reader.ReadInt(1, kMaxValue));
	}
	if (name == "attack_boost") {
		const int turns = reader.ReadInt(1, kMaxValue);
		return std::make_unique<AttackBoostStatus>(turns,
				reader.ReadInt(1, kMaxValue));
	}
	if (name == "item") {
		const std::string item_name = reader.ReadWord();
		const std::optional<ItemKind> kind = item_catalog_.KindNamed(item_name);
		if (!kind.has_value()) {
			throw std::runtime_error("unknown item '" + item_name + "'");
		}
		return std::make_unique<ItemPickupStatus>(*item_catalog_.Create(*kind));
	}
	throw std::runtime_error("unknown status '" + name + "'");
}
