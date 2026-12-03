#pragma once
#include "../common/global_info.h"
#include "entity_group_name_widget.h"
#include <QWidget>
#include <QPushButton>
#include <string>

class ExcludedEntityGroupsWidget : public QWidget {
	Q_OBJECT
public:
	ExcludedEntityGroupsWidget(GlobalInfo& globalInfo);

	void updateWidget();

signals:
	void excludedEntityGroupNameChanged(const std::string&, const std::string&);
	void excludedEntityGroupAdded(const std::string&);
	void excludedEntityGroupRemoved(const std::string&);

private:
	EntityGroupNameWidget* addEntityGroupNameWidget();

private slots:
	void onEntityGroupNameChanged(const std::string& oldEntityGroupName, const std::string& newEntityGroupName);
	void onEntityGroupAdded(const std::string& entityGroup);
	void onEntityGroupRemoved(const std::string& entityGroup);
	void onAddEntityGroupClicked();

private:
	GlobalInfo& m_globalInfo;

public:
	QPushButton* addEntityGroupButton;
};