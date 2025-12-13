#include "ContactManager.h"
#include <QTextStream>
#include <QDebug>
#include <QRegularExpression>
#include <QDate>
#include <iostream>

ContactManager::ContactManager(QString _filename) : filename(_filename) {
    loadFromFile();
}

void ContactManager::addContact(const Contact& contact) {
    contacts.push_back(contact);
    if (!saveToFile()) {
        qWarning() << "Не удалось сохранить контакт в файл";
        contacts.pop_back(); // откатываем изменения в памяти
    }
}

void ContactManager::removeContact(int index) {
    if (index < 0 || index >= contacts.size()) {
        qWarning() << "Индекс контакта вне диапазона";
        return;
    }

    contacts.removeAt(index);

    if (!saveToFile()) {
        qWarning() << "Ошибка: не удалось сохранить изменения в файл";
    } else {
        qDebug() << "Контакт удален, индекс:" << index;
    }
}

void ContactManager::editContact(int index, const Contact& newContact) {
    if (index < 0 || index >= contacts.size()) {
        qWarning() << "Индекс контакта вне диапазона:" << index << "(доступно:" << contacts.size() << ")";
        return;
    }

    Contact oldContact = contacts[index];
    contacts[index] = newContact;

    if (!saveToFile()) {
        qWarning() << "Ошибка: не удалось сохранить изменения в файл";
        contacts[index] = oldContact;
    } else {
        qDebug() << "Контакт успешно изменен. Индекс:" << index;
    }
}

const QVector<Contact>& ContactManager::getContacts() const {
    return contacts;
}

QVector<Contact> ContactManager::searchContacts(const QString& searchText) const {
    if (searchText.isEmpty()) {
        return contacts;
    }

    QVector<Contact> result; //пустой вектор для хранения результатов поиска
    QString searchLower = searchText.toLower(); //преобразуем строку поиска в нижний регистр

    for (const Contact& contact : contacts) {
        //поиск по всем полям
        if (contact.getLastName().toLower().contains(searchLower) || //.contains(searchLower) - проверяем, содержит ли фамилия строку поиска
            contact.getFirstName().toLower().contains(searchLower) ||
            contact.getMiddleName().toLower().contains(searchLower) ||
            contact.getEmail().toLower().contains(searchLower) ||
            contact.getAddress().toLower().contains(searchLower) ||
            contact.getBirthDate().contains(searchText)) { //для даты сохраняем исходный регистр

            result.push_back(contact); //если контакт прошел проверку по любому из полей выше
            //то добавляем контакт в вектор результатов
            continue;
        }

        //поиск по телефонам
        QVector<QString> phones = contact.getPhoneNumbers();
        for (const QString& phone : phones) {
            if (phone.contains(searchText, Qt::CaseInsensitive)) { //Qt::CaseInsensitive - флаг "без учета регистра"
                result.push_back(contact);
                break;
            }
        }
    }

    return result;
}

bool ContactManager::saveToFile() {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "Не удалось открыть файл" << filename;
        return false;
    }

    QTextStream out(&file);
    out.setCodec("UTF-8");

    for (const auto& contact : contacts) {
        // Сохраняем основную информацию
        out << contact.getLastName() << "|"
            << contact.getFirstName() << "|"
            << contact.getMiddleName() << "|"
            << contact.getBirthDate() << "|"
            << contact.getEmail() << "|"
            << contact.getAddress() << "|";

        // Сохраняем телефоны
        QVector<QString> phones = contact.getPhoneNumbers();
        for (int i = 0; i < phones.size(); ++i) {
            out << phones[i];
            if (i < phones.size() - 1) {
                out << ";";
            }
        }
        out << "\n";
    }

    file.close();
    return true;
}

bool ContactManager::loadFromFile() {
    QFile file(filename);
    if (!file.exists()) {
        qDebug() << "Файл не существует, будет создан при сохранении";
        return true;
    }

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "Не удалось открыть файл для чтения:" << filename;
        return false;
    }

    contacts.clear();
    QTextStream in(&file);
    in.setCodec("UTF-8");

    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split("|");
        if (parts.size() >= 6) {
            QString lastName = parts[0];
            QString firstName = parts[1];
            QString middleName = parts[2];
            QString birthDateStr = parts[3];
            QString email = parts[4];
            QString address = parts[5];

            // Парсим дату рождения
            QStringList dateParts = birthDateStr.split(".");
            if (dateParts.size() == 3) {
                int day = dateParts[0].toInt();
                int month = dateParts[1].toInt();
                int year = dateParts[2].toInt();

                BirthDate birthDate(year, month, day);

                // Создаем контакт
                Contact contact(firstName, lastName, middleName, birthDate, address, email);

                // Добавляем телефоны (если есть)
                if (parts.size() > 6) {
                    QStringList phones = parts[6].split(";");
                    for (const QString& phone : phones) {
                        if (!phone.trimmed().isEmpty()) {
                            contact.addPhoneNumber(phone);
                        }
                    }
                }

                contacts.push_back(contact);
            }
        }
    }

    file.close();
    qDebug() << "Загружено контактов:" << contacts.size();
    return true;
}

void ContactManager::printAllContacts() const {
    std::cout << "\n=== ВСЕ КОНТАКТЫ ===\n";

    for (int i = 0; i < contacts.size(); ++i) {
        const Contact& contact = contacts[i];
        std::cout << i + 1 << ". "
                  << contact.getLastName().toStdString() << " "
                  << contact.getFirstName().toStdString() << " "
                  << contact.getMiddleName().toStdString() << "\n";
        std::cout << "   Дата рождения: " << contact.getBirthDate().toStdString() << "\n";
        std::cout << "   Email: " << contact.getEmail().toStdString() << "\n";
        std::cout << "   Адрес: " << contact.getAddress().toStdString() << "\n";

        QVector<QString> phones = contact.getPhoneNumbers();
        if (!phones.isEmpty()) {
            std::cout << "   Телефоны: ";
            for (int j = 0; j < phones.size(); ++j) {
                std::cout << phones[j].toStdString();
                if (j < phones.size() - 1) std::cout << ", ";
            }
            std::cout << "\n";
        }
        std::cout << "------------------------\n";
    }

    if (contacts.isEmpty()) {
        std::cout << "Контактов нет\n";
    }
}

int ContactManager::getContactsCount() const {
    return contacts.size();
}

bool ContactManager::hasContacts() const {
    return !contacts.isEmpty();
}
