#pragma once
#include "../common/global_info.h"
#include <QUndoCommand>
#include <string>

class RemoveEntitiesEntityGroupCommand : public QUndoCommand {
public:
	RemoveEntitiesEntityGroupCommand(GlobalInfo& globalInfo, const std::vector<EntityID>& entityIDs, const std::string& entityGroup);

	void undo();
	void redo();

private:
	GlobalInfo& m_globalInfo;

	std::vector<EntityID> m_entityIDs;
	std::string m_removedEntityGroup;
};