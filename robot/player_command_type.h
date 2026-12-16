#ifndef ROBOT_LAB_PLAYER_COMMAND_TYPE_H_
#define ROBOT_LAB_PLAYER_COMMAND_TYPE_H_

enum class PlayerCommandType {
	kMove,
	kSelectSlot,
	kUseItem,
	kTargetCell,
	kCancel,
	kSwitchView,
	kEndTurn,
	kSave,
	kLoad,
	kToMenu,
	kExit
};

#endif
