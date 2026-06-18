#pragma once

#include "Package.hpp"

#include <QString>
#include <Qt>
#include <QWidget>
#include <string>
#include <vector>

class QListWidget;
class QPushButton;
class QTextEdit;

class InstallerWindow : public QWidget {
public:
    explicit InstallerWindow(std::vector<Package> packages, QWidget *parent = nullptr);

private:
    void loadSelectedState();
    std::vector<std::string> selectedIds() const;
    void setAllPackagesChecked(Qt::CheckState state);
    void installSelected();
    void appendStatus(const QString &message);

    std::vector<Package> packages_;
    QListWidget *packageList_;
    QPushButton *installButton_;
    QTextEdit *logView_;
};
