#ifndef CONTACT_H
#define CONTACT_H

#include <QString>
#include <QVector>
#include "BirthDate.h"

class Contact {
    int id;
    QString firstName;
    QString lastName;
    QString middleName;
    BirthDate birthDate;
    QString address;
    QString email;
    QVector<QString> phoneNumbers;

public:
    Contact(QString _firstName = "", QString _lastName = "", QString _middleName = "", const BirthDate& _birthDate = BirthDate(1900, 1, 1), QString _address = "", QString _email = "");
    Contact(int _id = -1, QString _firstName = "", QString _lastName = "", QString _middleName = "", const BirthDate& _birthDate = BirthDate(1900, 1, 1), QString _address = "", QString _email = "");
    Contact(const Contact &contact);
    //SETTERS
    void setFirstName(const QString& _firstName);
    void setLastName(const QString& _lastName);
    void setMiddleName(const QString& _middleName);
    void setBirthDate(const BirthDate& _birthDate);
    void setAddress(const QString& _address);
    void setEmail(const QString& _email);
    void setPhoneNumbers(const QVector<QString>& _phoneNumbers);
    //GETTERS
    QString getFirstName() const;
    QString getLastName() const;
    QString getMiddleName() const;
    QString getBirthDate() const;
    QString getAddress() const;
    QString getEmail() const;
    QVector<QString> getPhoneNumbers() const;
    //МЕТОДЫ ДЛЯ РАБОТЫ С ТЕЛЕФОНАМИ
    void addPhoneNumber(const QString& phone); //добавить один телефон
    void addPhoneNumbers(const QVector<QString>& phones); //добавить несколько телефонов
    void removePhoneNumber(size_t index); //удалить телефон по индексу
    void clearPhoneNumbers(); //очистить все телефоны
    size_t getPhoneNumbersCount() const; //получить количество телефонов
    bool hasPhoneNumbers() const; //проверить есть ли телефоны
    const QString& getPhoneNumber(size_t index) const; //получить телефон по индексу
    //МЕТОДЫ ДЛЯ РАБОТЫ С ID
    int getId() const;
    void setId(int _id);
    //ВАЛИДАЦИЯ ДАННЫХ
    static bool startsWithLetter(const QString& name); //начинается с буквы
    static bool noHyphenAtEdges(const QString& name); //не начинается и не заканчивается дефисом
    static bool containsOnlyAllowedChars(const QString& name); //только разрешенные символы
    static QString normalizeNameField(const QString& name); //удаляем лишние пробелы
    static bool validateNameField(const QString& name); //проверка одного поля на соответствие требованиям
    static QString normalizeEmail(const QString& email);
    static bool validateEmail(const QString& email);
    bool validateNames() const; //проверка всех полей (фио) на соответствие требованиям
    bool validatePhoneNumbers() const;
    static bool isValidPhoneNumber(const QString& phone); // Вспомогательный метод для проверки одного номера

};

#endif //CONTACT_H
