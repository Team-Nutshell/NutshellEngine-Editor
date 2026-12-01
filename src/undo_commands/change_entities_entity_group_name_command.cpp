#include "change_entities_entity_group_name_command.h"

ChangeEntitiesEntityGroupNameCommand::ChangeEntitiesEntityGroupNameCommand(GlobalInfo& globalInfo, const std::vector<EntityID>& entityIDs, const std::string& oldEntityGroupName, const std::string& newEntityGroupName) : m_globalInfo(globalInfo) {
	if (entityIDs.size() == 1) {
		setText(QString::fromStdString(m_globalInfo.localization.getString("undo_change_entity_group_name_entity", { oldEntityGroupName, newEntityGroupName, m_globalInfo.entities[entityIDs[0]].name })));
	}
	else {
		setText(QString::fromStdString(m_globalInfo.localization.getString("undo_change_entity_group_name_entities", { oldEntityGroupName, newEntityGroupName })));
	}
	m_entityIDs = entityIDs;
	m_oldEntityGroupName = oldEntityGroupName;
	m_newEntityGroupName = newEntityGroupName;
}

void ChangeEntitiesEntityGroupNameCommand::undo() {
	for (size_t i = 0; i < m_entityIDs.size(); i++) {
		std::vector<std::string>::iterator it = std::find(m_globalInfo.entities[m_entityIDs[i]].entityGroups.begin(), m_globalInfo.entities[m_entityIDs[i]].entityGroups.end(), m_newEntityGroupName);
		if (it != m_globalInfo.entities[m_entityIDs[i]].entityGroups.end()) {
			*it = m_oldEntityGroupName;

			it = std::find(it, m_globalInfo.entities[m_entityIDs[i]].entityGroups.end(), m_newEntityGroupName);

			emit m_globalInfo.signalEmitter.changeEntityGroupName(m_entityIDs[i], m_newEntityGroupName, m_oldEntityGroupName);
		}
	}
}

void ChangeEntitiesEntityGroupNameCommand::redo() {
	for (size_t i = 0; i < m_entityIDs.size(); i++) {
		std::vector<std::string>::iterator it = std::find(m_globalInfo.entities[m_entityIDs[i]].entityGroups.begin(), m_globalInfo.entities[m_entityIDs[i]].entityGroups.end(), m_oldEntityGroupName);
		if (it != m_globalInfo.entities[m_entityIDs[i]].entityGroups.end()) {
			*it = m_newEntityGroupName;

			it = std::find(it, m_globalInfo.entities[m_entityIDs[i]].entityGroups.end(), m_oldEntityGroupName);

			emit m_globalInfo.signalEmitter.changeEntityGroupName(m_entityIDs[i], m_oldEntityGroupName, m_newEntityGroupName);
		}
	}
}
