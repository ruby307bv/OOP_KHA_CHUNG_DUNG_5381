#ifndef ROBOT_LAB_STATUS_CODEC_H_
#define ROBOT_LAB_STATUS_CODEC_H_

#include <memory>
#include <ostream>

#include "item_catalog.h"
#include "status.h"
#include "status_list.h"

class TokenReader;

class StatusCodec {
public:
	void Write(const Status& status, std::ostream& stream) const;
	void WriteCellStatuses(const StatusList& statuses,
			std::ostream& stream) const;
	void WriteRobotStatuses(const StatusList& statuses,
			std::ostream& stream) const;

	std::unique_ptr<Status> Read(TokenReader& reader) const;

private:
	static constexpr int kMaxValue = 100000;

	void WriteMatching(const StatusList& statuses, bool include_expired,
			std::ostream& stream) const;

	ItemCatalog item_catalog_;
};

#endif
