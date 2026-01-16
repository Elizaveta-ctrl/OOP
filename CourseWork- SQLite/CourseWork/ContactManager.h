#ifndef CONTACTMANAGER_H
#define CONTACTMANAGER_H

#include "Contact.h"
#include "DBaseManager.h"
#include <QVector>
#include <QString>
#include <QFile>

class ContactManager {
    QVector<Contact> contacts;
    QString filename;
    DBaseManager dbManager;
    bool dbConnected;

public:
    ContactManager(QString _filename = "contacts.txt");

    // Основные операции с контактами
    void addContact(const Contact& contact);
    void removeContact(int index);
    void editContact(int index, const Contact& newContact);
    const QVector<Contact>& getContacts() const;
    QVector<Contact> searchContacts(const QString& searchText) const;

    // Работа с файлами
    bool saveToFile();
    bool loadFromFile();

    // Работа с базой данных
    bool saveToDatabase();
    bool loadFromDatabase();
    bool isDbConnected() const { return dbConnected; }

    // Вспомогательные методы
    void printAllContacts() const;
    int getContactsCount() const;
    bool hasContacts() const;
private:
    void updateContactIds();
};

#endif // CONTACTMANAGER_H
