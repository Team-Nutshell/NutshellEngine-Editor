#include "entity_groups_widget.h"
#include "main_window.h"
#include "../common/save_title_changer.h"
#include "../undo_commands/add_entities_entity_group_command.h"
#include "../undo_commands/remove_entities_entity_group_command.h"
#include "../undo_commands/change_entities_entity_group_name_command.h"
#include <QVBoxLayout>

EntityGroupsWidget::EntityGroupsWidget(GlobalInfo& globalInfo) : m_globalInfo(globalInfo) {
	setLayout(new QVBoxLayout());
	layout()->setContentsMargins(0, 0, 0, 0);
	addEntityGroupButton = new QPushButton("+");
	layout()->addWidget(addEntityGroupButton);

	connect(&globalInfo.signalEmitter, &SignalEmitter::selectEntitySignal, this, &EntityGroupsWidget::onEntitySelected);
	connect(addEntityGroupButton, &QPushButton::clicked, this, &EntityGroupsWidget::onAddEntityGroupClicked);
	connect(&globalInfo.signalEmitter, &SignalEmitter::addEntityEntityGroup, this, &EntityGroupsWidget::updateWidget);
	connect(&globalInfo.signalEmitter, &SignalEmitter::removeEntityEntityGroup, this, &EntityGroupsWidget::updateWidget);
	connect(&globalInfo.signalEmitter, &SignalEmitter::changeEntityGroupName, this, &EntityGroupsWidget::updateWidget);
	connect(&globalInfo.signalEmitter, &SignalEmitter::addEntityEntityGroup, this, &EntityGroupsWidget::updateMainWindow);
	connect(&globalInfo.signalEmitter, &SignalEmitter::removeEntityEntityGroup, this, &EntityGroupsWidget::updateMainWindow);
	connect(&globalInfo.signalEmitter, &SignalEmitter::changeEntityGroupName, this, &EntityGroupsWidget::updateMainWindow);
}

void EntityGroupsWidget::updateWidget() {
	if (m_globalInfo.currentEntityID != NO_ENTITY) {
		QLayoutItem* item = nullptr;
		while ((layout()->count() != 1) && (item = layout()->takeAt(0))) {
			delete item->widget();
			delete item;
		}

		for (const std::string& entityGroupName : m_globalInfo.entities[m_globalInfo.currentEntityID].entityGroups) {
			EntityGroupNameWidget* newEntityGroupNameWidget = addEntityGroupNameWidget();
			newEntityGroupNameWidget->setText(entityGroupName);
		}
	}
}

void EntityGroupsWidget::updateMainWindow() {
	SaveTitleChanger::change(m_globalInfo.mainWindow);
}

EntityGroupNameWidget* EntityGroupsWidget::addEntityGroupNameWidget() {
	EntityGroupNameWidget* newEntityGroupNameWidget = new EntityGroupNameWidget(m_globalInfo);
	static_cast<QVBoxLayout*>(layout())->insertWidget(layout()->count() - 1, newEntityGroupNameWidget);

	connect(newEntityGroupNameWidget, &EntityGroupNameWidget::changeEntityGroupNameSignal, this, &EntityGroupsWidget::onEntityGroupNameChanged);
	connect(newEntityGroupNameWidget, &EntityGroupNameWidget::addEntityGroupSignal, this, &EntityGroupsWidget::onEntityGroupAdded);
	connect(newEntityGroupNameWidget, &EntityGroupNameWidget::removeEntityGroupSignal, this, &EntityGroupsWidget::onEntityGroupRemoved);

	return newEntityGroupNameWidget;
}

void EntityGroupsWidget::onEntitySelected() {
	updateWidget();
}

void EntityGroupsWidget::onEntityGroupNameChanged(const std::string& oldEntityGroupName, const std::string& newEntityGroupName) {
	std::vector<EntityID> changedEntityIDs = { m_globalInfo.currentEntityID };
	for (EntityID otherSelectedEntityID : m_globalInfo.otherSelectedEntityIDs) {
		changedEntityIDs.push_back(otherSelectedEntityID);
	}
	m_globalInfo.actionUndoStack->push(new ChangeEntitiesEntityGroupNameCommand(m_globalInfo, changedEntityIDs, oldEntityGroupName, newEntityGroupName));

	SaveTitleChanger::change(m_globalInfo.mainWindow);

	updateWidget();
}

void EntityGroupsWidget::onEntityGroupAdded(const std::string& entityGroup) {
	std::vector<EntityID> changedEntityIDs = { m_globalInfo.currentEntityID };
	for (EntityID otherSelectedEntityID : m_globalInfo.otherSelectedEntityIDs) {
		changedEntityIDs.push_back(otherSelectedEntityID);
	}
	m_globalInfo.actionUndoStack->push(new AddEntitiesEntityGroupCommand(m_globalInfo, changedEntityIDs, entityGroup));

	SaveTitleChanger::change(m_globalInfo.mainWindow);

	updateWidget();
}

void EntityGroupsWidget::onEntityGroupRemoved(const std::string& entityGroup) {
	std::vector<EntityID> changedEntityIDs = { m_globalInfo.currentEntityID };
	for (EntityID otherSelectedEntityID : m_globalInfo.otherSelectedEntityIDs) {
		changedEntityIDs.push_back(otherSelectedEntityID);
	}
	m_globalInfo.actionUndoStack->push(new RemoveEntitiesEntityGroupCommand(m_globalInfo, changedEntityIDs, entityGroup));

	SaveTitleChanger::change(m_globalInfo.mainWindow);

	updateWidget();
}

void EntityGroupsWidget::onAddEntityGroupClicked() {
	addEntityGroupNameWidget();
}