#include "InstallerWindow.hpp"
#include "PackageRepository.hpp"

#include <QApplication>
#include <QCoreApplication>
#include <QMessageBox>

#include <exception>
#include <filesystem>
#include <utility>

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);

    try {
        std::filesystem::current_path(QCoreApplication::applicationDirPath().toStdString());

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
