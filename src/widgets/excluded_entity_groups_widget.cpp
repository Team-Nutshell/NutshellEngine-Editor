#include "excluded_entity_groups_widget.h"
#include <QVBoxLayout>

ExcludedEntityGroupsWidget::ExcludedEntityGroupsWidget(GlobalInfo& globalInfo) : m_globalInfo(globalInfo) {
	setLayout(new QVBoxLayout());
	layout()->setContentsMargins(0, 0, 0, 0);
	addEntityGroupButton = new QPushButton("+");
	layout()->addWidget(addEntityGroupButton);

	connect(addEntityGroupButton, &QPushButton::clicked, this, &ExcludedEntityGroupsWidget::onAddEntityGroupClicked);
	connect(&globalInfo.signalEmitter, &SignalEmitter::addEntityEntityGroup, this, &ExcludedEntityGroupsWidget::updateWidget);
	connect(&globalInfo.signalEmitter, &SignalEmitter::removeEntityEntityGroup, this, &ExcludedEntityGroupsWidget::updateWidget);
}

void ExcludedEntityGroupsWidget::updateWidget() {
	if ((m_globalInfo.currentEntityID != NO_ENTITY) && m_globalInfo.entities[m_globalInfo.currentEntityID].collidable) {
		QLayoutItem* item = nullptr;
		while ((layout()->count() != 1) && (item = layout()->takeAt(0))) {
			delete item->widget();
			delete item;
		}

		for (const std::string& entityGroupName : m_globalInfo.entities[m_globalInfo.currentEntityID].collidable->excludedEntityGroups) {
			EntityGroupNameWidget* newEntityGroupNameWidget = addEntityGroupNameWidget();
			newEntityGroupNameWidget->setText(entityGroupName);
		}
	}
}

EntityGroupNameWidget* ExcludedEntityGroupsWidget::addEntityGroupNameWidget() {
	EntityGroupNameWidget* newEntityGroupNameWidget = new EntityGroupNameWidget(m_globalInfo);
	static_cast<QVBoxLayout*>(layout())->insertWidget(layout()->count() - 1, newEntityGroupNameWidget);

	connect(newEntityGroupNameWidget, &EntityGroupNameWidget::changeEntityGroupNameSignal, this, &ExcludedEntityGroupsWidget::onEntityGroupNameChanged);
	connect(newEntityGroupNameWidget, &EntityGroupNameWidget::addEntityGroupSignal, this, &ExcludedEntityGroupsWidget::onEntityGroupAdded);
	connect(newEntityGroupNameWidget, &EntityGroupNameWidget::removeEntityGroupSignal, this, &ExcludedEntityGroupsWidget::onEntityGroupRemoved);

	return newEntityGroupNameWidget;
}

void ExcludedEntityGroupsWidget::onEntityGroupNameChanged(const std::string& oldEntityGroupName, const std::string& newEntityGroupName) {
	emit excludedEntityGroupNameChanged(oldEntityGroupName, newEntityGroupName);

	updateWidget();
}

void ExcludedEntityGroupsWidget::onEntityGroupAdded(const std::string& entityGroup) {
	emit excludedEntityGroupAdded(entityGroup);

	updateWidget();
}

void ExcludedEntityGroupsWidget::onEntityGroupRemoved(const std::string& entityGroup) {
	emit excludedEntityGroupRemoved(entityGroup);

	updateWidget();
}

void ExcludedEntityGroupsWidget::onAddEntityGroupClicked() {
	addEntityGroupNameWidget();
}