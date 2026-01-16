#include "DBaseManager.h"

DBaseManager::DBaseManager(const QString &databaseName) : dbName(databaseName)
{
    db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbName);
}

DBaseManager::~DBaseManager()
{
    if (db.isOpen()) {
        db.close();
    }
}

bool DBaseManager::connect()
{
    if (!db.open()) {
        qWarning() << "Не удалось открыть базу данных:" << db.lastError().text();
        return false;
    }

    if (!createTables()) {
        qWarning() << "Не удалось создать таблицы в базе данных";
        return false;
    }

    qDebug() << "Подключение к базе данных установлено успешно";
    return true;
}

void DBaseManager::disconnect()
{
    if (db.isOpen()) {
        db.close();
    }
}

bool DBaseManager::isConnected() const
{
    return db.isOpen();
}

bool DBaseManager::createTables()
{
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query;

    // Создаем таблицу для контактов
    QString createContactsTable =
        "CREATE TABLE IF NOT EXISTS contacts ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "first_name TEXT NOT NULL,"
        "last_name TEXT NOT NULL,"
        "middle_name TEXT,"
        "birth_day INTEGER NOT NULL,"
        "birth_month INTEGER NOT NULL,"
        "birth_year INTEGER NOT NULL,"
        "email TEXT,"
        "address TEXT"
        ")";

    if (!query.exec(createContactsTable)) {
        qWarning() << "Не удалось создать таблицу contacts:" << query.lastError().text();
        return false;
    }

    // Создаем таблицу для телефонов
    QString createPhonesTable =
        "CREATE TABLE IF NOT EXISTS phones ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "contact_id INTEGER NOT NULL,"
        "phone_number TEXT NOT NULL,"
        "FOREIGN KEY (contact_id) REFERENCES contacts(id) ON DELETE CASCADE"
        ")";

    if (!query.exec(createPhonesTable)) {
        qWarning() << "Не удалось создать таблицу phones:" << query.lastError().text();
        return false;
    }

    // Включаем поддержку внешних ключей
    query.exec("PRAGMA foreign_keys = ON");

    return true;
}

bool DBaseManager::addContact(const Contact &contact)
{
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query;

    // Начинаем транзакцию
    db.transaction();

    // Вставляем основной контакт
    query.prepare(
        "INSERT INTO contacts (first_name, last_name, middle_name, "
        "birth_day, birth_month, birth_year, email, address) "
        "VALUES (:first_name, :last_name, :middle_name, "
        ":birth_day, :birth_month, :birth_year, :email, :address)"
    );

    query.bindValue(":first_name", contact.getFirstName());
    query.bindValue(":last_name", contact.getLastName());
    query.bindValue(":middle_name", contact.getMiddleName());

    // Парсим дату рождения
    QString birthDateStr = contact.getBirthDate();
    QStringList dateParts = birthDateStr.split(".");
    if (dateParts.size() == 3) {
        query.bindValue(":birth_day", dateParts[0].toInt());
        query.bindValue(":birth_month", dateParts[1].toInt());
        query.bindValue(":birth_year", dateParts[2].toInt());
    } else {
        db.rollback();
        return false;
    }

    query.bindValue(":email", contact.getEmail());
    query.bindValue(":address", contact.getAddress());

    if (!query.exec()) {
        qWarning() << "Ошибка при добавлении контакта:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // Получаем ID только что добавленного контакта
    int contactId = query.lastInsertId().toInt();

    // Добавляем телефоны
    QVector<QString> phones = contact.getPhoneNumbers();
    for (const QString &phone : phones) {
        query.prepare("INSERT INTO phones (contact_id, phone_number) VALUES (:contact_id, :phone_number)");
        query.bindValue(":contact_id", contactId);
        query.bindValue(":phone_number", phone);

        if (!query.exec()) {
            qWarning() << "Ошибка при добавлении телефона:" << query.lastError().text();
            db.rollback();
            return false;
        }
    }

    db.commit();
    return true;
}

bool DBaseManager::updateContact(int id, const Contact &contact)
{
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query;

    // Начинаем транзакцию
    db.transaction();

    // Обновляем основной контакт
    query.prepare(
        "UPDATE contacts SET "
        "first_name = :first_name, "
        "last_name = :last_name, "
        "middle_name = :middle_name, "
        "birth_day = :birth_day, "
        "birth_month = :birth_month, "
        "birth_year = :birth_year, "
        "email = :email, "
        "address = :address "
        "WHERE id = :id"
    );

    query.bindValue(":id", id);
    query.bindValue(":first_name", contact.getFirstName());
    query.bindValue(":last_name", contact.getLastName());
    query.bindValue(":middle_name", contact.getMiddleName());

    // Парсим дату рождения
    QString birthDateStr = contact.getBirthDate();
    QStringList dateParts = birthDateStr.split(".");
    if (dateParts.size() == 3) {
        query.bindValue(":birth_day", dateParts[0].toInt());
        query.bindValue(":birth_month", dateParts[1].toInt());
        query.bindValue(":birth_year", dateParts[2].toInt());
    } else {
        db.rollback();
        return false;
    }

    query.bindValue(":email", contact.getEmail());
    query.bindValue(":address", contact.getAddress());

    if (!query.exec()) {
        qWarning() << "Ошибка при обновлении контакта:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // Удаляем старые телефоны
    query.prepare("DELETE FROM phones WHERE contact_id = :contact_id");
    query.bindValue(":contact_id", id);

    if (!query.exec()) {
        qWarning() << "Ошибка при удалении старых телефонов:" << query.lastError().text();
        db.rollback();
        return false;
    }

    // Добавляем новые телефоны
    QVector<QString> phones = contact.getPhoneNumbers();
    for (const QString &phone : phones) {
        query.prepare("INSERT INTO phones (contact_id, phone_number) VALUES (:contact_id, :phone_number)");
        query.bindValue(":contact_id", id);
        query.bindValue(":phone_number", phone);

        if (!query.exec()) {
            qWarning() << "Ошибка при добавлении телефона:" << query.lastError().text();
            db.rollback();
            return false;
        }
    }

    db.commit();
    return true;
}

bool DBaseManager::deleteContact(int id)
{
    if (!db.isOpen()) {
        return false;
    }

    QSqlQuery query;
    query.prepare("DELETE FROM contacts WHERE id = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qWarning() << "Ошибка при удалении контакта:" << query.lastError().text();
        return false;
    }

    return true;
}

QVector<Contact> DBaseManager::loadAllContacts()
{
    QVector<Contact> contacts;

    if (!db.isOpen()) {
        return contacts;
    }

    QSqlQuery query("SELECT * FROM contacts ORDER BY last_name, first_name");

    while (query.next()) {
        int id = query.value("id").toInt();
        QString firstName = query.value("first_name").toString();
        QString lastName = query.value("last_name").toString();
        QString middleName = query.value("middle_name").toString();

        int day = query.value("birth_day").toInt();
        int month = query.value("birth_month").toInt();
        int year = query.value("birth_year").toInt();

        QString email = query.value("email").toString();
        QString address = query.value("address").toString();

        // Создаем BirthDate
        BirthDate birthDate(year, month, day);

        // Создаем контакт
        Contact contact(firstName, lastName, middleName, birthDate, address, email);

        // Загружаем телефоны для этого контакта
        QSqlQuery phoneQuery;
        phoneQuery.prepare("SELECT phone_number FROM phones WHERE contact_id = :contact_id");
        phoneQuery.bindValue(":contact_id", id);

        if (phoneQuery.exec()) {
            while (phoneQuery.next()) {
                QString phone = phoneQuery.value("phone_number").toString();
                contact.addPhoneNumber(phone);
            }
        }

        contacts.push_back(contact);
    }

    return contacts;
}

int DBaseManager::getNextContactId()
{
    if (!db.isOpen()) {
        return 1;
    }

    QSqlQuery query("SELECT MAX(id) as max_id FROM contacts");
    if (query.next()) {
        int maxId = query.value("max_id").toInt();
        return maxId + 1;
    }

    return 1;
}

QString DBaseManager::getLastError() const
{
    return db.lastError().text();
}
