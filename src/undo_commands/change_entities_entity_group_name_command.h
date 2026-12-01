#pragma once
#include "../common/global_info.h"
#include <QUndoCommand>
#include <string>

class ChangeEntitiesEntityGroupNameCommand : public QUndoCommand {
public:
	ChangeEntitiesEntityGroupNameCommand(GlobalInfo& globalInfo, const std::vector<EntityID>& entityIDs, const std::string& oldEntityGroupName, const std::string& newEntityGroupName);

	void undo();
	void redo();

private:
	GlobalInfo& m_globalInfo;

	std::vector<EntityID> m_entityIDs;
	std::string m_oldEntityGroupName;
	std::string m_newEntityGroupName;
};