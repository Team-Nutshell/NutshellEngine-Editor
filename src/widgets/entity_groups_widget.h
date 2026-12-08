#pragma once
#include "../common/global_info.h"
#include "entity_group_name_widget.h"
#include <QWidget>
#include <QPushButton>
#include <string>

class EntityGroupsWidget : public QWidget {
	Q_OBJECT
public:
	EntityGroupsWidget(GlobalInfo& globalInfo);

private:
	void updateWidget();
	void updateMainWindow();

	EntityGroupNameWidget* addEntityGroupNameWidget();

private slots:
	void onEntitySelected();
	void onEntityGroupNameChanged(const std::string& oldEntityGroupName, const std::string& newEntityGroupName);
	void onEntityGroupAdded(const std::string& entityGroup);
	void onEntityGroupRemoved(const std::string& entityGroup);
	void onAddEntityGroupClicked();

private:
	GlobalInfo& m_globalInfo;

public:
	QPushButton* addEntityGroupButton;
};