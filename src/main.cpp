#include "InstallerWindow.hpp"
#include "PackageRepository.hpp"

#include <QApplication>
#include <QCoreApplication>
#include <QDir>
#include <QMessageBox>

#include <exception>
#include <utility>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    try {
        if (!QDir::setCurrent(QCoreApplication::applicationDirPath())) {
            QMessageBox::critical(nullptr, "InstallerAgent", "Failed to set application directory.");
            return 1;
        }

        auto packages = LoadPackagesFromJson();

        InstallerWindow window(std::move(packages));
        window.resize(640, 520);
        window.show();

        return app.exec();
    } catch (const std::exception &error) {
        QMessageBox::critical(nullptr, "InstallerAgent", error.what());
        return 1;
    }
}
