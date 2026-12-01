#include "remove_entities_entity_group_command.h"

RemoveEntitiesEntityGroupCommand::RemoveEntitiesEntityGroupCommand(GlobalInfo& globalInfo, const std::vector<EntityID>& entityIDs, const std::string& entityGroup) : m_globalInfo(globalInfo) {
	if (entityIDs.size() == 1) {
		setText(QString::fromStdString(m_globalInfo.localization.getString("undo_remove_entity_group_entity", { m_globalInfo.entities[entityIDs[0]].name, entityGroup })));
	}
	else {
		setText(QString::fromStdString(m_globalInfo.localization.getString("undo_remove_entity_group_entities", { entityGroup })));
	}
	m_entityIDs = entityIDs;
	m_removedEntityGroup = entityGroup;
}

void RemoveEntitiesEntityGroupCommand::undo() {
	for (size_t i = 0; i < m_entityIDs.size(); i++) {
		std::vector<std::string>::iterator it = std::find(m_globalInfo.entities[m_entityIDs[i]].entityGroups.begin(), m_globalInfo.entities[m_entityIDs[i]].entityGroups.end(), m_removedEntityGroup);
		if (it == m_globalInfo.entities[m_entityIDs[i]].entityGroups.end()) {
			m_globalInfo.entities[m_entityIDs[i]].entityGroups.push_back(m_removedEntityGroup);

			emit m_globalInfo.signalEmitter.addEntityEntityGroup(m_entityIDs[i], m_removedEntityGroup);
		}
	}
}

void RemoveEntitiesEntityGroupCommand::redo() {
	for (size_t i = 0; i < m_entityIDs.size(); i++) {
		size_t beforeSize = m_globalInfo.entities[m_entityIDs[i]].entityGroups.size();
		m_globalInfo.entities[m_entityIDs[i]].entityGroups.erase(std::remove(m_globalInfo.entities[m_entityIDs[i]].entityGroups.begin(), m_globalInfo.entities[m_entityIDs[i]].entityGroups.end(), m_removedEntityGroup), m_globalInfo.entities[m_entityIDs[i]].entityGroups.end());
		if (m_globalInfo.entities[m_entityIDs[i]].entityGroups.size() != beforeSize) {
			emit m_globalInfo.signalEmitter.removeEntityEntityGroup(m_entityIDs[i], m_removedEntityGroup);
		}
	}
}
