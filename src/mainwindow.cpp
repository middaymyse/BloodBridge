#include "mainwindow.h"
#include <QLabel>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QFrame>
#include <QWidget>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <QFile>
#include <QTextStream>
#include <QDir>
#include <QCoreApplication>
#include <QInputDialog>
#include <queue>
#include <utility>
#include <map>
#include <QTimer>
#include <vector>
#include <limits>
#include <functional>
#include <QHash>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{

    setWindowTitle("BloodBridge - Emergency Blood Network");
    resize(1200, 750);

    QWidget *central = new QWidget(this);
    setCentralWidget(central);

    QHBoxLayout *root = new QHBoxLayout(central);
    root->setContentsMargins(0, 0, 0, 0);
    root->setSpacing(0);

    // SIDEBAR
    QWidget *sidebar = new QWidget;
    sidebar->setFixedWidth(240);
    sidebar->setStyleSheet("background-color: #14243A;");

    QVBoxLayout *sideLayout = new QVBoxLayout(sidebar);
    sideLayout->setContentsMargins(20, 30, 20, 20);

    QLabel *logo = new QLabel("♥ BloodBridge");
    logo->setStyleSheet(
        "color: white; font-size: 25px; font-weight: bold;"
    );
    sideLayout->addWidget(logo);

    QLabel *menuTitle = new QLabel("MAIN MENU");
    menuTitle->setStyleSheet(
        "color: #FFCCCC; font-size: 12px; margin-top: 35px;"
    );
    sideLayout->addWidget(menuTitle);

    QStringList menuItems = {
        "Dashboard",
        "Register Donor",
        "Find Donors",
        "Emergency Request",
        "Blood Inventory",
        "All Records",
        "Find Shortest Route",
        "Manage Donor Availability",
        "Search Donor (Hash Map)",
        "Search Donor (BST)"
    };
    auto registerDonorAction = [this]() {

    QDialog dialog(this);
    dialog.setWindowTitle("Register New Donor");
    dialog.resize(400, 350);

    QFormLayout form(&dialog);

    QLineEdit name;
    QSpinBox age;
    QComboBox bloodGroup;
    QLineEdit city;
    QLineEdit phone;

    age.setRange(18, 100);

    bloodGroup.addItems({
        "A+", "A-", "B+", "B-",
        "AB+", "AB-", "O+", "O-"
    });

    form.addRow("Full Name:", &name);
    form.addRow("Age:", &age);
    form.addRow("Blood Group:", &bloodGroup);
    form.addRow("City:", &city);
    form.addRow("Phone:", &phone);

    QDialogButtonBox buttons(
        QDialogButtonBox::Save | QDialogButtonBox::Cancel
    );

    form.addRow(&buttons);

    connect(&buttons, &QDialogButtonBox::accepted,
            &dialog, &QDialog::accept);

    connect(&buttons, &QDialogButtonBox::rejected,
            &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {

        if (name.text().isEmpty() ||
            city.text().isEmpty() ||
            phone.text().isEmpty()) {

            QMessageBox::warning(
                this, "Error",
                "Please fill all the fields."
            );
            return;
        }

        QString dataPath =
    QDir(QCoreApplication::applicationDirPath())
    .absoluteFilePath("../../data");

        QDir().mkpath(dataPath);

        QFile file(dataPath + "/donors.txt");

        if (!file.open(QIODevice::Append | QIODevice::Text)) {
            QMessageBox::critical(
                this, "Error", "Unable to save donor."
            );
            return;
        }

        QTextStream out(&file);

        
out << name.text() << "|"
    << age.value() << "|"
    << bloodGroup.currentText() << "|"
    << city.text() << "|"
    << phone.text() << "|"
    << "Available" << "\n";


        file.close();

        QMessageBox::information(
            this, "Success",
            "Donor registered successfully!"
        );
    }
};


auto manageDonorAvailabilityAction = [this]() {

    QString dataPath =
        QDir(QCoreApplication::applicationDirPath())
        .absoluteFilePath("../../data");

    QFile file(dataPath + "/donors.txt");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(
            this, "Error", "Donor file not found!"
        );
        return;
    }

    QList<QStringList> donors;
    QStringList options;

    QTextStream in(&file);

    while (!in.atEnd()) {

        QStringList fields = in.readLine().split("|");

        if (fields.size() < 5)
            continue;

        if (fields.size() == 5)
            fields.append("Available");

        int index = donors.size();

        options.append(
            QString::number(index + 1) + ". " +
            fields[0] + " | " +
            fields[2] + " | " +
            fields[3] + " | " +
            fields[5]
        );

        donors.append(fields);
    }

    file.close();

    if (donors.isEmpty()) {
        QMessageBox::information(
            this, "Donors", "No donors found!"
        );
        return;
    }

    bool ok;

    QString selected = QInputDialog::getItem(
        this,
        "Manage Donor Availability",
        "Select a donor:",
        options, 0, false, &ok
    );

    if (!ok)
        return;

    int index = options.indexOf(selected);

    QStringList statuses = {
        "Available", "Unavailable"
    };

    QString status = QInputDialog::getItem(
        this,
        "Update Availability",
        "Select donor availability:",
        statuses, 0, false, &ok
    );

    if (!ok)
        return;

    donors[index][5] = status;

    QFile saveFile(dataPath + "/donors.txt");

    if (!saveFile.open(
            QIODevice::WriteOnly |
            QIODevice::Text |
            QIODevice::Truncate)) {

        QMessageBox::critical(
            this, "Error", "Unable to update donor!"
        );
        return;
    }

    QTextStream out(&saveFile);

    for (const QStringList &fields : donors) {
        out << fields.join("|") << "\n";
    }

    saveFile.close();

    QMessageBox::information(
        this,
        "Success",
        donors[index][0] + " is now " + status
    );
};


auto findDonorsAction = [this]() {

    QString dataPath =
        QDir(QCoreApplication::applicationDirPath())
        .absoluteFilePath("../../data");

    // Load pending emergency requests
    QFile requestFile(dataPath + "/requests.txt");

    if (!requestFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::information(
            this, "Requests", "No emergency requests found!"
        );
        return;
    }

    QList<QStringList> requests;
    QStringList requestOptions;
    QList<int> pendingIndexes;

    QTextStream requestIn(&requestFile);

    while (!requestIn.atEnd()) {

        QStringList fields = requestIn.readLine().split("|");

        if (fields.size() < 5)
            continue;

        if (fields.size() == 5)
            fields.append("Pending");

        int index = requests.size();
        requests.append(fields);

        if (fields[5].trimmed() == "Pending") {

            requestOptions.append(
                fields[0] + " | " +
                fields[1] + " | " +
                fields[2] + " | " +
                fields[3] + " units | " +
                fields[4]
            );

            pendingIndexes.append(index);
        }
    }

    requestFile.close();

    if (requestOptions.isEmpty()) {
        QMessageBox::information(
            this, "Blood Matching",
            "No pending emergency requests found!"
        );
        return;
    }

    bool ok;

    QString selectedRequest = QInputDialog::getItem(
        this,
        "Pending Requests",
        "Select an emergency request:",
        requestOptions, 0, false, &ok
    );

    if (!ok)
        return;

    int requestIndex = requestOptions.indexOf(selectedRequest);
    int actualIndex = pendingIndexes[requestIndex];

    QString patientGroup = requests[actualIndex][1];

    // Blood group compatibility
    QStringList groups = {
        "A+", "A-", "B+", "B-",
        "AB+", "AB-", "O+", "O-"
    };

    QMap<QString, QStringList> compatibility;

    compatibility["A+"] = {"A+", "A-", "O+", "O-"};
    compatibility["A-"] = {"A-", "O-"};
    compatibility["B+"] = {"B+", "B-", "O+", "O-"};
    compatibility["B-"] = {"B-", "O-"};
    compatibility["AB+"] = groups;
    compatibility["AB-"] = {"AB-", "A-", "B-", "O-"};
    compatibility["O+"] = {"O+", "O-"};
    compatibility["O-"] = {"O-"};

    // Load compatible donors
    QFile donorFile(dataPath + "/donors.txt");

    if (!donorFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(
            this, "Error", "Donor file not found!"
        );
        return;
    }

    QStringList donorOptions;
    QStringList donorRecords;

    QTextStream donorIn(&donorFile);

    while (!donorIn.atEnd()) {

        QString line = donorIn.readLine();
        QStringList fields = line.split("|");

        if (fields.size() < 5)
            continue;

        QString donorGroup = fields[2].trimmed();
        // Old donor records are treated as Available
if (fields.size() >= 6 &&
    fields[5].trimmed() != "Available") {
    continue;
}

        if (compatibility[patientGroup].contains(donorGroup)) {

            donorOptions.append(
                fields[0] + " | " +
                donorGroup + " | " +
                fields[3] + " | " +
                fields[4]
            );

            donorRecords.append(line);
        }
    }

    donorFile.close();

    // Bubble Sort
    for (int i = 0; i < donorOptions.size() - 1; i++) {

        for (int j = 0; j < donorOptions.size() - i - 1; j++) {

            QStringList donor1 = donorRecords[j].split("|");
            QStringList donor2 = donorRecords[j + 1].split("|");

            int rank1 = compatibility[patientGroup].indexOf(
                donor1[2].trimmed()
            );

            int rank2 = compatibility[patientGroup].indexOf(
                donor2[2].trimmed()
            );

            bool shouldSwap = (rank1 > rank2);

            if (rank1 == rank2 &&
                donor1[0].compare(donor2[0], Qt::CaseInsensitive) > 0) {
                shouldSwap = true;
            }

            if (shouldSwap) {
                donorOptions.swapItemsAt(j, j + 1);
                donorRecords.swapItemsAt(j, j + 1);
            }
        }
    }

    if (donorOptions.isEmpty()) {
        QMessageBox::information(
            this, "Blood Matching",
            "No compatible donors found!"
        );
        return;
    }

    // Select donor
    QString selectedDonor = QInputDialog::getItem(
        this,
        "Compatible Donors",
        "Patient: " + requests[actualIndex][0] +
        "\nBlood Group: " + patientGroup +
        "\nSelect a compatible donor:",
        donorOptions, 0, false, &ok
    );

    if (!ok)
        return;

    int donorIndex = donorOptions.indexOf(selectedDonor);
    QStringList donor = donorRecords[donorIndex].split("|");

    QMessageBox::StandardButton confirm =
        QMessageBox::question(
            this,
            "Confirm Blood Match",
            "Patient: " + requests[actualIndex][0] +
            "\nDonor: " + donor[0] +
            "\nDonor Blood Group: " + donor[2] +
            "\n\nConfirm this match?",
            QMessageBox::Yes | QMessageBox::No
        );

    if (confirm != QMessageBox::Yes)
        return;

    // Save successful match
    QFile matchFile(dataPath + "/matches.txt");

    if (!matchFile.open(QIODevice::Append | QIODevice::Text)) {
        QMessageBox::critical(
            this, "Error", "Unable to save match!"
        );
        return;
    }

    QTextStream matchOut(&matchFile);

    matchOut << patientGroup << "|"
             << donor[0] << "|"
             << donor[2] << "|"
             << donor[3] << "|"
             << donor[4] << "\n";

    matchFile.close();

    // Update request status to Matched
    requests[actualIndex][5] = "Matched";

    QFile saveFile(dataPath + "/requests.txt");

    if (!saveFile.open(
            QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {

        QMessageBox::critical(
            this, "Error",
            "Match saved, but request status could not be updated!"
        );
        return;
    }

    QTextStream saveOut(&saveFile);

    for (const QStringList &fields : requests) {
        saveOut << fields.join("|") << "\n";
    }

    saveFile.close();

    QMessageBox::information(
        this,
        "Match Successful",
        "Donor successfully matched!\n\n"
        "Patient: " + requests[actualIndex][0] +
        "\nDonor: " + donor[0] +
        "\nRequest Status: Matched"
    );
};


    
    auto emergencyRequestAction = [this]() {

        QDialog dialog(this);
        dialog.setWindowTitle("Create Emergency Blood Request");
        dialog.resize(400, 320);

        QFormLayout form(&dialog);

        QLineEdit patientName;
        QComboBox bloodGroup;
        QLineEdit hospital;
        QSpinBox units;
        QComboBox urgency;

        bloodGroup.addItems({
            "A+", "A-", "B+", "B-",
            "AB+", "AB-", "O+", "O-"
        });

        units.setRange(1, 20);

        urgency.addItems({
            "Critical", "High", "Normal"
        });

        form.addRow("Patient Name:", &patientName);
        form.addRow("Blood Group:", &bloodGroup);
        form.addRow("Hospital:", &hospital);
        form.addRow("Units Required:", &units);
        form.addRow("Urgency:", &urgency);

        QDialogButtonBox buttons(
            QDialogButtonBox::Save | QDialogButtonBox::Cancel
        );

        form.addRow(&buttons);

        connect(&buttons, &QDialogButtonBox::accepted,
                &dialog, &QDialog::accept);

        connect(&buttons, &QDialogButtonBox::rejected,
                &dialog, &QDialog::reject);

        if (dialog.exec() == QDialog::Accepted) {

            if (patientName.text().isEmpty() ||
                hospital.text().isEmpty()) {

                QMessageBox::warning(
                    this, "Error",
                    "Please fill all the fields."
                );
                return;
            }

            QString dataPath =
                QDir(QCoreApplication::applicationDirPath())
                .absoluteFilePath("../../data");

            QDir().mkpath(dataPath);

            QFile file(dataPath + "/requests.txt");

            if (!file.open(QIODevice::Append | QIODevice::Text)) {
                QMessageBox::critical(
                    this, "Error", "Unable to save request."
                );
                return;
            }

            QTextStream out(&file);

            
out << patientName.text() << "|"
    << bloodGroup.currentText() << "|"
    << hospital.text() << "|"
    << units.value() << "|"
    << urgency.currentText() << "|"
    << "Pending" << "\n";


            file.close();

            QMessageBox::information(
                this, "Success",
                "Emergency request created successfully!"
            );
        }
    };
    

    

auto viewRequestsAction = [this]() {

    QString dataPath =
        QDir(QCoreApplication::applicationDirPath())
        .absoluteFilePath("../../data");

    QStringList choices = {
        "View Donor Records",
        "Manage Emergency Requests",
        "View Successful Matches"
    };

    bool ok;

    QString choice = QInputDialog::getItem(
        this, "All Records",
        "Select records to view:",
        choices, 0, false, &ok
    );

    if (!ok)
        return;

    // 1. VIEW DONOR RECORDS
    if (choice == "View Donor Records") {

        QFile file(dataPath + "/donors.txt");

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QMessageBox::information(this, "Donors", "No donor records found.");
            return;
        }

        QString output = "DONOR RECORDS\n\n";
        QTextStream in(&file);

        while (!in.atEnd()) {
            QStringList fields = in.readLine().split("|");

            if (fields.size() < 5)
                continue;

            QString availability =
                fields.size() >= 6 ? fields[5] : "Available";

            output += "Name: " + fields[0] +
                      "\nBlood Group: " + fields[2] +
                      "\nCity: " + fields[3] +
                      "\nPhone: " + fields[4] +
                      "\nAvailability: " + availability +
                      "\n-------------------------\n";
        }

        file.close();
        QMessageBox::information(this, "Donor Records", output);
    }

    // 2. MANAGE EMERGENCY REQUESTS
    else if (choice == "Manage Emergency Requests") {

        QFile file(dataPath + "/requests.txt");

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QMessageBox::information(this, "Requests", "No emergency requests found.");
            return;
        }

        QList<QStringList> records;
        std::priority_queue<std::pair<int, int>> requestQueue;

        QTextStream in(&file);

        while (!in.atEnd()) {

            QStringList fields = in.readLine().split("|");

            if (fields.size() < 5)
                continue;

            if (fields.size() == 5)
                fields.append("Pending");

            int priority = 1;

            if (fields[4].trimmed() == "Critical")
                priority = 3;
            else if (fields[4].trimmed() == "High")
                priority = 2;

            int index = records.size();
            records.append(fields);
            requestQueue.push({priority, index});
        }

        file.close();

        if (records.isEmpty()) {
            QMessageBox::information(this, "Requests", "No requests found.");
            return;
        }

        QStringList options;
        QList<int> orderedIndexes;

        while (!requestQueue.empty()) {

            int index = requestQueue.top().second;
            requestQueue.pop();

            QStringList fields = records[index];

            options.append(
                QString::number(orderedIndexes.size() + 1) +
                ". " + fields[0] +
                " | " + fields[1] +
                " | " + fields[4] +
                " | Status: " + fields[5]
            );

            orderedIndexes.append(index);
        }

        QString selected = QInputDialog::getItem(
            this, "Emergency Requests",
            "Select a request to update:",
            options, 0, false, &ok
        );

        if (!ok)
            return;

        int selectedIndex = options.indexOf(selected);

        if (selectedIndex < 0)
            return;

        int recordIndex = orderedIndexes[selectedIndex];

        QStringList statuses = {
            "Pending", "Matched", "Completed"
        };

        QString newStatus = QInputDialog::getItem(
            this, "Update Status",
            "Select new status:",
            statuses, 0, false, &ok
        );

        if (!ok)
            return;

        records[recordIndex][5] = newStatus;

        QFile saveFile(dataPath + "/requests.txt");

        if (!saveFile.open(
                QIODevice::WriteOnly | QIODevice::Text | QIODevice::Truncate)) {

            QMessageBox::critical(this, "Error", "Unable to update request!");
            return;
        }

        QTextStream out(&saveFile);

        for (const QStringList &fields : records)
            out << fields.join("|") << "\n";

        saveFile.close();

        QMessageBox::information(
            this, "Success",
            "Request status updated to: " + newStatus
        );
    }

    // 3. VIEW SUCCESSFUL MATCHES
    else if (choice == "View Successful Matches") {

        QFile file(dataPath + "/matches.txt");

        if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
            QMessageBox::information(this, "Matches", "No successful matches found.");
            return;
        }

        QString output = "SUCCESSFUL DONOR MATCHES\n\n";
        QTextStream in(&file);
        int count = 0;

        while (!in.atEnd()) {

            QStringList fields = in.readLine().split("|");

            if (fields.size() < 5)
                continue;

            count++;

            output += "Match #" + QString::number(count) +
                      "\nPatient Blood Group: " + fields[0] +
                      "\nDonor Name: " + fields[1] +
                      "\nDonor Blood Group: " + fields[2] +
                      "\nCity: " + fields[3] +
                      "\nPhone: " + fields[4] +
                      "\n-------------------------\n";
        }

        file.close();

        if (count == 0)
            output = "No successful matches found.";

        QMessageBox::information(this, "Successful Matches", output);
    }
};


auto hashSearchDonorAction = [this]() {

    QString dataPath =
        QDir(QCoreApplication::applicationDirPath())
        .absoluteFilePath("../../data");

    QFile file(dataPath + "/donors.txt");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::information(this, "Search", "No donor records found.");
        return;
    }

    // Hash Map: Key -> Donor Records
    QHash<QString, QStringList> donorHash;

    QTextStream in(&file);

    while (!in.atEnd()) {

        QStringList fields = in.readLine().split("|");

        if (fields.size() < 5)
            continue;

        QString availability =
            fields.size() >= 6 ? fields[5].trimmed() : "Available";

        if (availability != "Available")
            continue;

        QString details =
            "Name: " + fields[0] +
            "\nBlood Group: " + fields[2] +
            "\nCity: " + fields[3] +
            "\nPhone: " + fields[4] +
            "\nAvailability: " + availability;

        donorHash["name:" + fields[0].trimmed().toLower()].append(details);
        donorHash["phone:" + fields[4].trimmed()].append(details);
        donorHash["blood:" + fields[2].trimmed().toUpper()].append(details);
    }

    file.close();

    QStringList searchTypes = {
        "Name", "Phone Number", "Blood Group"
    };

    bool ok;

    QString type = QInputDialog::getItem(
        this, "Hash Map Search",
        "Select search type:",
        searchTypes, 0, false, &ok
    );

    if (!ok)
        return;

    QString query = QInputDialog::getText(
        this, "Search Donor",
        "Enter " + type + ":",
        QLineEdit::Normal, "", &ok
    ).trimmed();

    if (!ok || query.isEmpty())
        return;

    QString key;

    if (type == "Name")
        key = "name:" + query.toLower();
    else if (type == "Phone Number")
        key = "phone:" + query;
    else
        key = "blood:" + query.toUpper();

    QStringList results = donorHash.value(key);

    if (results.isEmpty()) {
        QMessageBox::information(
            this, "Search Results", "No available donor found."
        );
        return;
    }

    QString output;

    for (int i = 0; i < results.size(); i++) {
        output += "Donor " + QString::number(i + 1) +
                  "\n" + results[i] +
                  "\n-------------------------\n";
    }

    QMessageBox::information(
        this, "Donor Search Results", output
    );
};


auto bstSearchDonorAction = [this]() {

    QString dataPath =
        QDir(QCoreApplication::applicationDirPath())
        .absoluteFilePath("../../data");

    QFile file(dataPath + "/donors.txt");

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::information(
            this, "BST Search", "No donor records found!"
        );
        return;
    }

    struct DonorNode {
        QString key;
        QString details;
        DonorNode *left;
        DonorNode *right;

        DonorNode(QString k, QString d)
            : key(k), details(d), left(nullptr), right(nullptr) {}
    };

    DonorNode *root = nullptr;

    // BST INSERTION
    std::function<void(DonorNode*&, QString, QString)> insert =
        [&](DonorNode *&node, QString key, QString details) {

        if (node == nullptr) {
            node = new DonorNode(key, details);
        }
        else if (key < node->key) {
            insert(node->left, key, details);
        }
        else if (key > node->key) {
            insert(node->right, key, details);
        }
        else {
            node->details += "\n\n" + details;
        }
    };

    QTextStream in(&file);

    while (!in.atEnd()) {

        QStringList fields = in.readLine().split("|");

        if (fields.size() < 5)
            continue;

        QString availability =
            fields.size() >= 6 ? fields[5].trimmed() : "Available";

        if (availability != "Available")
            continue;

        QString key = fields[0].trimmed().toLower();

        QString details =
            "Name: " + fields[0] +
            "\nBlood Group: " + fields[2] +
            "\nCity: " + fields[3] +
            "\nPhone: " + fields[4];

        insert(root, key, details);
    }

    file.close();

    // SEARCH IN BST
    QString name = QInputDialog::getText(
        this,
        "BST Donor Search",
        "Enter donor name:"
    ).trimmed().toLower();

    if (name.isEmpty())
        return;

    DonorNode *current = root;

    while (current != nullptr && current->key != name) {

        if (name < current->key)
            current = current->left;
        else
            current = current->right;
    }

    if (current != nullptr) {
        QMessageBox::information(
            this, "BST Search Result",
            current->details
        );
    }
    else {
        QMessageBox::information(
            this, "BST Search Result",
            "Donor not found!"
        );
    }

    // FREE BST MEMORY
    std::function<void(DonorNode*)> clearTree =
        [&](DonorNode *node) {

        if (node == nullptr)
            return;

        clearTree(node->left);
        clearTree(node->right);
        delete node;
    };

    clearTree(root);
};

auto manageInventoryAction = [this]() {

    QString dataPath =
        QDir(QCoreApplication::applicationDirPath())
        .absoluteFilePath("../../data");

    QDir().mkpath(dataPath);

    QFile file(dataPath + "/blood_inventory.txt");

    std::map<QString, int> inventory;

    if (file.open(QIODevice::ReadOnly | QIODevice::Text)) {

        QTextStream in(&file);

        while (!in.atEnd()) {
            QStringList fields = in.readLine().split("|");

            if (fields.size() == 2) {
                inventory[fields[0].trimmed()] =
                    fields[1].trimmed().toInt();
            }
        }

        file.close();
    }

    QStringList options = {
        "View Inventory",
        "Add / Update Stock"
    };

    bool ok;

    QString choice = QInputDialog::getItem(
        this, "Blood Inventory",
        "Choose an operation:",
        options, 0, false, &ok
    );

    if (!ok)
        return;

    if (choice == "View Inventory") {

        QString result = "AVAILABLE BLOOD INVENTORY\n\n";

        if (inventory.empty()) {
            result = "No inventory records found.";
        }
        else {
            for (const auto &item : inventory) {
                result += item.first + " : " +
                    QString::number(item.second) +
                    " units\n";
            }
        }

        QMessageBox::information(
            this, "Blood Inventory", result
        );

        return;
    }

    QStringList groups = {
        "A+", "A-", "B+", "B-",
        "AB+", "AB-", "O+", "O-"
    };

    QString group = QInputDialog::getItem(
        this, "Add Blood Stock",
        "Select Blood Group:",
        groups, 0, false, &ok
    );

    if (!ok)
        return;

    int units = QInputDialog::getInt(
        this, "Add Blood Stock",
        "Enter units to add:",
        1, 1, 1000, 1, &ok
    );

    if (!ok)
        return;

    inventory[group] += units;

    if (!file.open(QIODevice::WriteOnly |
                   QIODevice::Text |
                   QIODevice::Truncate)) {

        QMessageBox::critical(
            this, "Error",
            "Unable to update inventory."
        );

        return;
    }

    QTextStream out(&file);

    for (const auto &item : inventory) {
        out << item.first << "|"
            << item.second << "\n";
    }

    file.close();

    QMessageBox::information(
        this, "Success",
        group + " inventory updated!\nAvailable units: " +
        QString::number(inventory[group])
    );
};



auto findRouteAction = [this]() {

    // Graph represented using adjacency list
    std::map<QString, std::vector<std::pair<QString, int>>> graph;

    auto addEdge = [&](QString a, QString b, int distance) {
        graph[a].push_back({b, distance});
        graph[b].push_back({a, distance});
    };

    // Sample city connections and demo distances (km)
    addEdge("Delhi", "Noida", 20);
    addEdge("Delhi", "Gurugram", 30);
    addEdge("Delhi", "Ghaziabad", 25);
    addEdge("Noida", "Ghaziabad", 15);
    addEdge("Noida", "Faridabad", 25);
    addEdge("Gurugram", "Faridabad", 20);
    addEdge("Ghaziabad", "Meerut", 45);
    addEdge("Faridabad", "Agra", 50);

    QStringList cities = {
        "Delhi", "Noida", "Gurugram",
        "Ghaziabad", "Faridabad", "Meerut", "Agra"
    };

    bool ok;

    QString source = QInputDialog::getItem(
        this, "Shortest Route",
        "Select Starting City:",
        cities, 0, false, &ok
    );

    if (!ok)
        return;

    QString destination = QInputDialog::getItem(
        this, "Shortest Route",
        "Select Destination City:",
        cities, 0, false, &ok
    );

    if (!ok)
        return;

    if (source == destination) {
        QMessageBox::information(
            this, "Route",
            "Source and destination are the same."
        );
        return;
    }

    // Dijkstra's algorithm
    const int INF = std::numeric_limits<int>::max();

    std::map<QString, int> dist;
    std::map<QString, QString> parent;

    for (const QString &city : cities)
        dist[city] = INF;

    using Node = std::pair<int, QString>;

    std::priority_queue<
        Node, std::vector<Node>, std::greater<Node>
    > pq;

    dist[source] = 0;
    pq.push({0, source});

    while (!pq.empty()) {

        Node current = pq.top();
        pq.pop();

        int currentDistance = current.first;
        QString city = current.second;

        if (currentDistance > dist[city])
            continue;

        for (const auto &edge : graph[city]) {

            QString neighbour = edge.first;
            int weight = edge.second;

            if (dist[city] + weight < dist[neighbour]) {

                dist[neighbour] = dist[city] + weight;
                parent[neighbour] = city;

                pq.push({
                    dist[neighbour],
                    neighbour
                });
            }
        }
    }

    if (dist[destination] == INF) {
        QMessageBox::information(
            this, "Route",
            "No route found!"
        );
        return;
    }

    // Reconstruct shortest path
    QStringList path;
    QString current = destination;

    while (current != source) {
        path.prepend(current);
        current = parent[current];
    }

    path.prepend(source);

    QString result =
        "SHORTEST ROUTE FOUND!\n\n";

    result += "Route: " + path.join(" -> ");
    result += "\n\nTotal Distance: " +
        QString::number(dist[destination]) + " km";

    QMessageBox::information(
        this, "Dijkstra Shortest Path", result
    );
};

    for (const QString &item : menuItems) {
        QPushButton *btn = new QPushButton(item);
        btn->setMinimumHeight(45);
        btn->setStyleSheet(
    "QPushButton {"
    "color: #F8FAFC;"
    "background: transparent;"
    "text-align: left;"
    "padding-left: 16px;"
    "border: none;"
    "border-radius: 8px;"
    "font-size: 15px;"
    "font-weight: 500;"
    "}"
    "QPushButton:hover {"
    "background-color: #263B5A;"
    "color: white;"
    "}"
);
        sideLayout->addWidget(btn);
        if (item == "Register Donor") {
    connect(btn, &QPushButton::clicked,
            this, registerDonorAction);
}
else if (item == "Emergency Request") {
    connect(btn, &QPushButton::clicked,
            this, emergencyRequestAction);
}
else if (item == "Blood Inventory") {
    connect(btn, &QPushButton::clicked,
            this, manageInventoryAction);
}

else if (item == "All Records") {
    connect(btn, &QPushButton::clicked,
            this, viewRequestsAction);
}
else if (item == "Find Donors") {

    connect(btn, &QPushButton::clicked,
            this, findDonorsAction);

}
else if (item == "Find Shortest Route") {
    connect(btn, &QPushButton::clicked,
            this, findRouteAction);
}

else if (item == "Manage Donor Availability") {
    connect(btn, &QPushButton::clicked,
            this, manageDonorAvailabilityAction);
}

else if (item == "Search Donor (Hash Map)") {
    connect(btn, &QPushButton::clicked,
            this, hashSearchDonorAction);
}
else if (item == "Search Donor (BST)") {
    connect(btn, &QPushButton::clicked,
            this, bstSearchDonorAction);
}
}

    sideLayout->addStretch();

    QLabel *footer = new QLabel("Emergency Blood Network");
    footer->setStyleSheet("color: #FFCCCC; font-size: 11px;");
    sideLayout->addWidget(footer);

    root->addWidget(sidebar);

    // MAIN CONTENT
    QWidget *content = new QWidget;
    content->setStyleSheet("background-color: #F5F6FA;");

    QVBoxLayout *mainLayout = new QVBoxLayout(content);
    mainLayout->setContentsMargins(35, 30, 35, 25);
    mainLayout->setSpacing(20);

    QLabel *heading = new QLabel("Dashboard");
    heading->setStyleSheet(
        "font-size: 30px; font-weight: bold; color: #252525;"
    );
    mainLayout->addWidget(heading);

    QLabel *welcome = new QLabel(
        "Welcome to BloodBridge | Saving Lives Through Smart Connections"
    );
    welcome->setStyleSheet("font-size: 14px; color: #777777;");
    mainLayout->addWidget(welcome);

    // STATISTICS CARDS
    QGridLayout *statsLayout = new QGridLayout;
    statsLayout->setSpacing(18);

    QStringList statNames = {
        "Total Donors",
        "Active Requests",
        "Blood Groups",
        "Successful Matches"
    };

    
QString dataPath =
    QDir(QCoreApplication::applicationDirPath())
    .absoluteFilePath("../../data");

int totalDonors = 0;
int activeRequests = 0;
int availableGroups = 0;

// Count donors
QFile donorFile(dataPath + "/donors.txt");

if (donorFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
    QTextStream in(&donorFile);

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();

        if (!line.isEmpty())
            totalDonors++;
    }

    donorFile.close();
}

// Count emergency requests
QFile requestFile(dataPath + "/requests.txt");

if (requestFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
    QTextStream in(&requestFile);

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();

        if (!line.isEmpty())
            activeRequests++;
    }

    requestFile.close();
}

// Count blood groups with available stock
QFile inventoryFile(dataPath + "/blood_inventory.txt");

if (inventoryFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
    QTextStream in(&inventoryFile);

    while (!in.atEnd()) {
        QStringList fields = in.readLine().split("|");

        if (fields.size() == 2 &&
            fields[1].trimmed().toInt() > 0) {
            availableGroups++;
        }
    }

    inventoryFile.close();
}

QStringList statValues = {
    QString::number(totalDonors),
    QString::number(activeRequests),
    QString::number(availableGroups),
    "0"
};

    
QList<QLabel*> statValueLabels;

for (int i = 0; i < 4; i++) {
    QFrame *card = new QFrame;

    card->setStyleSheet(
        "QFrame {"
        "background-color: white;"
        "border: 1px solid #E5E7EB;"
        "border-top: 4px solid #B22222;"
        "border-radius: 12px;"
        "}"
    );

    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(16, 12, 16, 12);
    cardLayout->setSpacing(8);

    QLabel *name = new QLabel(statNames[i]);
    name->setStyleSheet(
        "color: #64748B;"
        "font-size: 14px;"
        "font-weight: 500;"
        "border: none;"
    );

    QLabel *value = new QLabel(statValues[i]);
    statValueLabels.append(value);

    value->setStyleSheet(
        "color: #B22222;"
        "font-size: 32px;"
        "font-weight: bold;"
        "border: none;"
    );

    cardLayout->addWidget(name);
    cardLayout->addWidget(value);

    statsLayout->addWidget(card, 0, i);
}


    mainLayout->addLayout(statsLayout);
// EMERGENCY ALERT DISPLAY
QLabel *alertsText = new QLabel;
alertsText->setWordWrap(true);
alertsText->setTextFormat(Qt::RichText);
auto refreshDashboard = [statValueLabels, dataPath, alertsText]() {

    int donors = 0;
    int requests = 0;
    int groups = 0;

    QFile donorFile(dataPath + "/donors.txt");

    if (donorFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&donorFile);

        while (!in.atEnd()) {
            if (!in.readLine().trimmed().isEmpty())
                donors++;
        }

        donorFile.close();
    }

    QFile requestFile(dataPath + "/requests.txt");

    if (requestFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&requestFile);

        while (!in.atEnd()) {
            if (!in.readLine().trimmed().isEmpty())
                requests++;
        }

        requestFile.close();
    }

    QFile inventoryFile(dataPath + "/blood_inventory.txt");

    if (inventoryFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&inventoryFile);

        while (!in.atEnd()) {
            QStringList fields = in.readLine().split("|");

            if (fields.size() == 2 &&
                fields[1].trimmed().toInt() > 0)
                groups++;
        }

        inventoryFile.close();
    }
    int matches = 0;

QFile matchFile(dataPath + "/matches.txt");

if (matchFile.open(QIODevice::ReadOnly | QIODevice::Text)) {
    QTextStream matchIn(&matchFile);

    while (!matchIn.atEnd()) {
        if (!matchIn.readLine().trimmed().isEmpty())
            matches++;
    }

    matchFile.close();
}
    statValueLabels[0]->setText(QString::number(donors));
    statValueLabels[1]->setText(QString::number(requests));
    statValueLabels[2]->setText(QString::number(groups));
    statValueLabels[3]->setText(QString::number(matches));
    // LOAD PENDING EMERGENCY ALERTS
QFile alertFile(dataPath + "/requests.txt");

QString alertHTML;
int pendingCount = 0;

if (alertFile.open(QIODevice::ReadOnly | QIODevice::Text)) {

    QTextStream alertIn(&alertFile);

    while (!alertIn.atEnd()) {

        QStringList fields = alertIn.readLine().split("|");

        if (fields.size() < 5)
            continue;

        QString status =
            fields.size() >= 6 ? fields[5].trimmed() : "Pending";

        if (status != "Pending")
            continue;

        QString urgency = fields[4].trimmed();

        QString color = "#16A34A";

        if (urgency == "Critical")
            color = "#DC2626";
        else if (urgency == "High")
            color = "#EA580C";

        alertHTML +=
            "<div style='padding:8px; border-bottom:1px solid #E5E7EB;'>"
            "<span style='color:" + color +
            "; font-weight:bold;'>[" + urgency.toHtmlEscaped() +
            "]</span> " +
            fields[0].toHtmlEscaped() +
            " requires " + fields[1].toHtmlEscaped() +
            " blood at " + fields[2].toHtmlEscaped() +
            " (" + fields[3].toHtmlEscaped() + " units)"
            "</div>";

        pendingCount++;
    }

    alertFile.close();
}

if (pendingCount == 0) {
    alertHTML = "<span style='color:#16A34A;'>No pending emergency requests.</span>";
}

alertsText->setText(alertHTML);
};

QTimer *dashboardTimer = new QTimer(this);

connect(dashboardTimer, &QTimer::timeout,
        this, refreshDashboard);

refreshDashboard();
dashboardTimer->start(1000);

    // QUICK ACTIONS
    QLabel *actionsTitle = new QLabel("Quick Actions");
    actionsTitle->setStyleSheet(
        "font-size: 22px; font-weight: bold; color: #252525;"
    );
    mainLayout->addWidget(actionsTitle);

    QGridLayout *actionsLayout = new QGridLayout;
    actionsLayout->setSpacing(18);

    QStringList actions = {
        "Register New Donor",
        "Find Compatible Donors",
        "Create Emergency Request",
        "Manage Blood Inventory"
    };

    for (int i = 0; i < actions.size(); i++) {
        QPushButton *btn = new QPushButton(actions[i]);
        btn->setMinimumHeight(75);
        btn->setStyleSheet(
    "QPushButton {"
    "background: white;"
    "color: #8B0000;"
    "font-size: 16px;"
    "font-weight: bold;"
    "border: 1px solid #E5B5B5;"
    "border-radius: 12px;"
    "padding: 12px;"
    "}"
    "QPushButton:hover {"
    "background-color: #8B0000;"
    "color: white;"
    "border: 1px solid #8B0000;"
    "}"
);

        if (i == 0) {
    connect(btn, &QPushButton::clicked,
            this, registerDonorAction);
}
else if (i == 1) {
    connect(btn, &QPushButton::clicked,
            this, findDonorsAction);
}
else if (i == 2) {
    connect(btn, &QPushButton::clicked,
            this, emergencyRequestAction);
}
else if (i == 3) {
    connect(btn, &QPushButton::clicked,
            this, manageInventoryAction);
}

        actionsLayout->addWidget(btn, i / 2, i % 2);
    }

    mainLayout->addLayout(actionsLayout);

// RECENT ACTIVITY
QFrame *activityCard = new QFrame;
activityCard->setStyleSheet(
    "QFrame { background: white; border-radius: 12px; }"
);

QVBoxLayout *activityLayout = new QVBoxLayout(activityCard);

QLabel *activityTitle = new QLabel("Recent Activity");
activityTitle->setStyleSheet(
    "font-size: 20px; font-weight: bold; color: #14243A;"
);
activityLayout->addWidget(activityTitle);

QLabel *activityText = new QLabel(
    "• Donor registration and availability management\n"
    "• Emergency requests and priority processing\n"
    "• Blood inventory and donor matching\n"
    "• Shortest route calculation"
);

activityText->setStyleSheet(
    "font-size: 14px; color: #555555; padding: 8px;"
);
activityLayout->addWidget(activityText);

mainLayout->addWidget(activityCard);
// EMERGENCY ALERT PANEL
QFrame *alertCard = new QFrame;

alertCard->setStyleSheet(
    "QFrame {"
    "background: white;"
    "border-radius: 12px;"
    "border-left: 5px solid #DC2626;"
    "}"
);

QVBoxLayout *alertLayout = new QVBoxLayout(alertCard);

QLabel *alertTitle = new QLabel("Emergency Alerts");

alertTitle->setStyleSheet(
    "font-size: 20px;"
    "font-weight: bold;"
    "color: #14243A;"
    "border: none;"
);

alertLayout->addWidget(alertTitle);
alertLayout->addWidget(alertsText);

mainLayout->addWidget(alertCard);
mainLayout->addStretch();

    QLabel *bottom = new QLabel(
        "BloodBridge | Intelligent Emergency Blood Matching System"
    );
    bottom->setAlignment(Qt::AlignCenter);
    bottom->setStyleSheet("color: #999; font-size: 12px;");
    mainLayout->addWidget(bottom);

    root->addWidget(content);
}
