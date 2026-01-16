#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QInputDialog>
#include <QFileDialog>
#include <QDate>
#include <QDebug>
#include <QStandardItemModel>
#include <QStandardItem>
#include <exception>
#include <QHeaderView>
#include <QSortFilterProxyModel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , currentIndex(-1) //индекс контакта не выбран
{
    ui->setupUi(this); //загружает интерфейс из .ui файла

    //создание и настройка моделей данных
    model = new QStandardItemModel(this); //стандартная модель данных для таблицы
    proxyModel = new QSortFilterProxyModel(this);

    model->setHorizontalHeaderLabels(QStringList() //устанавливает заголовки столбцов таблицы
        << "Фамилия"
        << "Имя"
        << "Отчество"
        << "Дата рождения"
        << "Телефоны"
        << "Email"
        << "Адрес");

    //настройка прокси-модели
    proxyModel->setSourceModel(model); //связываеем прокси-модель с основной моделью
    proxyModel->setSortCaseSensitivity(Qt::CaseInsensitive); //делаем сортировку нечувствительной к регистру

    ui->tableView_3->setModel(proxyModel);    //устанавливаем прокси-модель в таблицу

    ui->tableView_3->setSortingEnabled(true); //включаем сортировку по клику на заголовки

    ui->tableView_3->horizontalHeader()->setStretchLastSection(true); //растягивает последний столбец
    ui->tableView_3->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView_3->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->phoneListWidget->setSelectionMode(QAbstractItemView::SingleSelection);

    ui->tableView_3->setStyleSheet( //применяет стили CSS к таблице
            "QTableView {"
            "   background-color: #FFE4E1;"
            "   alternate-background-color: #FFF0F5;"
            "   gridline-color: #FFB6C1;"
            "   color: black;"
            "   font-size: 10pt;"
            "}"
            "QTableView::item:selected {"
            "   background-color: #FF69B4;"
            "   color: white;"
            "}"
            "QHeaderView::section {"
            "   background-color: #FFB6C1;"
            "   color: black;"
            "   border: 1px solid #FF69B4;"
            "   padding: 4px;"
            "   font-weight: bold;"
            "}"
            "QHeaderView::section:hover {"
            "   background-color: #FFC0CB;"
            "}"
        );

    //настройка даты рождения
    ui->dateEdit->setDate(QDate::currentDate());
    ui->dateEdit->setMaximumDate(QDate::currentDate()); //запрещает выбор будущих дат

    //подключение сигналов к слотам: соединяет кнопки с соответствующими методами-обработчиками
    connect(ui->addButton, &QPushButton::clicked, this, &MainWindow::on_addButton_clicked);
    connect(ui->editButton, &QPushButton::clicked, this, &MainWindow::on_editButton_clicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &MainWindow::on_deleteButton_clicked);
    connect(ui->searchButton_3, &QPushButton::clicked, this, &MainWindow::on_searchButton_clicked);  // searchButton_3
    connect(ui->clearButton_3, &QPushButton::clicked, this, &MainWindow::on_clearButton_clicked);    // clearButton_3

    //подключение сигнала для поиска при вводе текста
    connect(ui->searchEdit_3, &QLineEdit::textChanged, this, &MainWindow::on_searchEdit_textChanged);  // searchEdit_3

    connect(ui->addPhoneButton, &QPushButton::clicked, this, [this]() {
        bool ok; //флаг результата диалога
        //открытие диалогового окна ввода текста
        QString phone = QInputDialog::getText(this, "Добавить телефон",
                                             "Введите номер телефона:",
                                             QLineEdit::Normal, //режим ввода (обычный текст)
                                             "+7(XXX)XXX-XX-XX", //подсказка формата
                                             &ok);
        if (ok && !phone.isEmpty()) { //если пользователь нажал OK И ввел непустой текст
            ui->phoneListWidget->addItem(phone);
        }
    });

    connect(ui->removePhoneButton, &QPushButton::clicked, this, [this]() {
        int row = ui->phoneListWidget->currentRow(); //получение индекса выбранного элемента в списке
        if (row >= 0) { //проверка: есть ли выбранный элемент
            delete ui->phoneListWidget->takeItem(row); //извлекает элемент из списка, возвращает указатель и освобождает память
        }
    });

    //подключение клика по таблице
    connect(ui->tableView_3, &QTableView::clicked, this, &MainWindow::on_tableView_clicked);  // tableView_3

    //обновляем таблицу
    updateTable();
}

MainWindow::~MainWindow()
{
    delete ui;
    delete model;
    delete proxyModel;
}

void MainWindow::updateTable() {
    model->removeRows(0, model->rowCount());
    updateTableWithContacts(contactManager.getContacts());
}

//основной метод отображения контактов в таблице
void MainWindow::updateTableWithContacts(const QVector<Contact>& contacts) {
    model->removeRows(0, model->rowCount()); //очистка таблицы

    for (int i = 0; i < contacts.size(); ++i) {
        const Contact& contact = contacts[i];

        //собираем телефоны в строку
        QString phones;
        QVector<QString> phoneNumbers = contact.getPhoneNumbers();
        for (int j = 0; j < phoneNumbers.size(); ++j) {
            phones += phoneNumbers[j];
            if (j < phoneNumbers.size() - 1) {
                phones += "\n";
            }
        }

        //добавляем строку в таблицу
        QList<QStandardItem*> rowItems;
        rowItems << new QStandardItem(contact.getLastName());
        rowItems << new QStandardItem(contact.getFirstName());
        rowItems << new QStandardItem(contact.getMiddleName());
        rowItems << new QStandardItem(contact.getBirthDate());
        rowItems << new QStandardItem(phones);
        rowItems << new QStandardItem(contact.getEmail());
        rowItems << new QStandardItem(contact.getAddress());

        model->appendRow(rowItems);
    }

    //автоматически подгоняем ширину столбцов
    ui->tableView_3->resizeColumnsToContents();
}

void MainWindow::clearForm()
{
    ui->firstNameEdit->clear();
    ui->lastNameEdit->clear();
    ui->middleNameEdit->clear();
    ui->dateEdit->setDate(QDate::currentDate());
    ui->emailEdit->clear();
    ui->addressEdit->clear();
    ui->phoneListWidget->clear();
    currentIndex = -1;
}

bool MainWindow::validateForm()
{
    //проверка имени
    QString firstName = ui->firstNameEdit->text().trimmed();
    if (firstName.isEmpty()) {
        ui->firstNameEdit->setFocus(); //если нет имени курсор перемещается в поле имени
        ui->firstNameEdit->selectAll(); //и весь текст (если есть) выделяется
        return false;
    }

    // Проверка фамилии
    QString lastName = ui->lastNameEdit->text().trimmed();
    if (lastName.isEmpty()) {

        ui->lastNameEdit->setFocus();
        ui->lastNameEdit->selectAll();
        return false;
    }

    // Проверка валидности полей ФИО
    if (!Contact::validateNameField(firstName)) {
        QMessageBox::warning(this, "Ошибка",
            "Поле 'Имя' содержит недопустимые символы или начинается/заканчивается дефисом.\n"
            "Разрешены только буквы, цифры, пробелы, дефисы и апострофы.");
        ui->firstNameEdit->setFocus();
        ui->firstNameEdit->selectAll();
        return false;
    }

    if (!Contact::validateNameField(lastName)) {
        QMessageBox::warning(this, "Ошибка",
            "Поле 'Фамилия' содержит недопустимые символы или начинается/заканчивается дефисом.\n"
            "Разрешены только буквы, цифры, пробелы, дефисы и апострофы.");
        ui->lastNameEdit->setFocus();
        ui->lastNameEdit->selectAll();
        return false;
    }

    // Проверка отчества (если не пустое)
    QString middleName = ui->middleNameEdit->text().trimmed();
    if (!middleName.isEmpty() && !Contact::validateNameField(middleName)) {
        QMessageBox::warning(this, "Ошибка",
            "Поле 'Отчество' содержит недопустимые символы или начинается/заканчивается дефисом.\n"
            "Разрешены только буквы, цифры, пробелы, дефисы и апострофы.");
        ui->middleNameEdit->setFocus();
        ui->middleNameEdit->selectAll();
        return false;
    }

    // Проверка даты рождения
    QDate birthDate = ui->dateEdit->date();
    if (birthDate > QDate::currentDate()) {
        QMessageBox::warning(this, "Ошибка", "Дата рождения не может быть в будущем");
        ui->dateEdit->setFocus();
        return false;
    }

    // Проверка email
    QString email = ui->emailEdit->text().trimmed();
    if (!email.isEmpty() && !Contact::validateEmail(email)) {
        QMessageBox::warning(this, "Ошибка", "Некорректный формат email");
        ui->emailEdit->setFocus();
        ui->emailEdit->selectAll();
        return false;
    }

    // Проверка телефонов
    for (int i = 0; i < ui->phoneListWidget->count(); ++i) {
        QString phone = ui->phoneListWidget->item(i)->text().trimmed();
        if (!phone.isEmpty()) {
            if (!Contact::isValidPhoneNumber(phone)) {
                QMessageBox::warning(this, "Ошибка",
                    QString("Некорректный формат телефона:\n%1\n\nДопустимые форматы:\n"
                            "8XXXXXXXXXX\n"
                            "+7XXXXXXXXXX\n"
                            "8(XXX)XXXXXXX\n"
                            "8(XXX)XXX-XX-XX").arg(phone));
                ui->addPhoneButton->setFocus();
                return false;
            }
        }
    }

    return true;
}

void MainWindow::fillFormFromContact(const Contact& contact)
{
    ui->firstNameEdit->setText(contact.getFirstName());
    ui->lastNameEdit->setText(contact.getLastName());
    ui->middleNameEdit->setText(contact.getMiddleName());

    QString dateStr = contact.getBirthDate();
    QStringList dateParts = dateStr.split('.');
    if (dateParts.size() == 3) {
        QDate date(dateParts[2].toInt(), dateParts[1].toInt(), dateParts[0].toInt());
        ui->dateEdit->setDate(date);
    }

    ui->emailEdit->setText(contact.getEmail());
    ui->addressEdit->setText(contact.getAddress());

    ui->phoneListWidget->clear();
    QVector<QString> phones = contact.getPhoneNumbers();
    for (const QString& phone : phones) {
        ui->phoneListWidget->addItem(phone);
    }
}

void MainWindow::on_addButton_clicked() //обработчик добавления нового контакта
{
    if (!validateForm()) { //проверяет форму перед созданием
        return;
    }

    try {
        QString firstName = ui->firstNameEdit->text().trimmed();
        QString lastName = ui->lastNameEdit->text().trimmed();
        QString middleName = ui->middleNameEdit->text().trimmed();

        QDate birthDate = ui->dateEdit->date();
        BirthDate bDate(birthDate.year(), birthDate.month(), birthDate.day());

        QString email = ui->emailEdit->text().trimmed();
        QString address = ui->addressEdit->text().trimmed();

        Contact newContact(firstName, lastName, middleName, bDate, address, email);

        for (int i = 0; i < ui->phoneListWidget->count(); ++i) {
            QString phone = ui->phoneListWidget->item(i)->text().trimmed();
            if (!phone.isEmpty()) {
                newContact.addPhoneNumber(phone);
            }
        }

        if (!newContact.validateNames()) {
            return;
        }

        contactManager.addContact(newContact);
        updateTable();
        clearForm();

        QMessageBox::information(this, "Успех", "Контакт успешно добавлен");

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка", QString("Ошибка при добавлении контакта: %1").arg(e.what()));
    }
}

void MainWindow::on_editButton_clicked()
{
    if (currentIndex < 0) { //проверка что контакт выбран
        QMessageBox::information(this, "Информация", "Выберите контакт для редактирования");
        return;
    }

    if (!validateForm()) {
        return;
    }

    try {
            //создание нового контакта
        QString firstName = ui->firstNameEdit->text().trimmed();
        QString lastName = ui->lastNameEdit->text().trimmed();
        QString middleName = ui->middleNameEdit->text().trimmed();

        QDate birthDate = ui->dateEdit->date();
        BirthDate bDate(birthDate.year(), birthDate.month(), birthDate.day());

        QString email = ui->emailEdit->text().trimmed();
        QString address = ui->addressEdit->text().trimmed();

        Contact updatedContact(firstName, lastName, middleName, bDate, address, email);

        for (int i = 0; i < ui->phoneListWidget->count(); ++i) {
            QString phone = ui->phoneListWidget->item(i)->text().trimmed();
            if (!phone.isEmpty()) {
                updatedContact.addPhoneNumber(phone);
            }
        }

        if (!updatedContact.validateNames()) {
            return;
        }

        contactManager.editContact(currentIndex, updatedContact);
        updateTable(); //обновление таблицы

        QMessageBox::information(this, "Успех", "Контакт успешно обновлен");

    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка", QString("Ошибка при редактировании контакта: %1").arg(e.what()));
    }
}

void MainWindow::on_deleteButton_clicked()
{
    if (currentIndex < 0) {
        QMessageBox::information(this, "Информация", "Выберите контакт для удаления");
        return;
    }

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Подтверждение удаления",
                                 "Вы уверены, что хотите удалить выбранный контакт?",
                                 QMessageBox::Yes | QMessageBox::No);

    if (reply == QMessageBox::Yes) {
        contactManager.removeContact(currentIndex);
        updateTable();
        clearForm();
        QMessageBox::information(this, "Успех", "Контакт успешно удален");
    }
}

void MainWindow::on_searchButton_clicked()
{
    QString searchText = ui->searchEdit_3->text().trimmed(); //получение текста

    if (searchText.isEmpty()) {
        updateTable();
        return;
    }

    QVector<Contact> foundContacts = contactManager.searchContacts(searchText);
    updateTableWithContacts(foundContacts);

    if (model->rowCount() == 0) {
        QMessageBox::information(this, "Поиск", "Контакты не найдены");
    }

    ui->tableView_3->resizeColumnsToContents();
}

void MainWindow::on_searchEdit_textChanged(const QString &text)
{
    //автоматический поиск при вводе
    if (text.trimmed().isEmpty()) {
        updateTable(); //если пусто - показывает все контакты
        return;
    }

    QVector<Contact> foundContacts = contactManager.searchContacts(text);
    updateTableWithContacts(foundContacts);
}

void MainWindow::on_clearButton_clicked()
{
    clearForm(); //очищает форму ввода
    ui->searchEdit_3->clear(); //очищает поле поиска
    updateTable(); //показывает все контакты
}

void MainWindow::on_tableView_clicked(const QModelIndex &index)
{
    //преобразует индекс из прокси-модели в индекс основной модели
    QModelIndex sourceIndex = proxyModel->mapToSource(index);
    int row = sourceIndex.row();

    if (row >= 0 && row < contactManager.getContactsCount()) {
        currentIndex = row;
        const Contact& contact = contactManager.getContacts()[row];
        fillFormFromContact(contact);
    }
}
