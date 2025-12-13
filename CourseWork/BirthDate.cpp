#include "BirthDate.h"
#include <iostream>
#include <stdexcept>
#include <string>
#include <ctime>     //для std::time_t, std::tm
#include <QDebug>
#include <QDate>

bool BirthDate::ValidDate(const int _year, const int _month, const int _day) {
    if (_month < 1 || _month > 12) return false;
    if (_day < 1 || _day > 31) return false;
    // Проверка месяцев с 30 днями
    if ((_month == 4 || _month == 6 || _month == 9 || _month == 11) && _day > 30)
        return false;
    // Проверка февраля
    if (_month == 2) {
        //год високосный, если он либо делится на 4 и не делится на 100, либо делится на 400
        bool isLeap = (_year % 4 == 0 && _year % 100 != 0) || (_year % 400 == 0);
        if (_day > (isLeap ? 29 : 28)) return false;
    }
    // Проверка, что дата не в будущем с использованием QDate
        QDate currentDate = QDate::currentDate();
        QDate inputDate(_year, _month, _day);

        // Проверяем валидность даты и что она не в будущем
        if (!inputDate.isValid() || inputDate > currentDate) {
            return false;
        }
        return true;
}

BirthDate::BirthDate(int _year, int _month, int _day) {
    //проверка валидности даты
    if (!ValidDate(_year, _month, _day)) {
        //создание сообщения об ошибке
        qWarning() << "Некорректная дата в конструкторе:" << QString::number(_day) << QString::number(_month) << QString::number(_year);
        //устанавливаем минимальную допустимую дату вместо исключения
        year = 1900;
        month = 1;
        day = 1;
        qWarning() << "Установлена дата по умолчанию: 1.1.1900";
        return;
    }
    //ошибок нет - сохраняем дату
    year = _year;
    month = _month;
    day = _day;
    qDebug() << "Создана дата:" << QString::number(day) << QString::number(month) << QString::number(year);
}

BirthDate::BirthDate(const BirthDate &OtherDate) {
    year = OtherDate.getYear();
    month = OtherDate.getMonth();
    day = OtherDate.getDay();
    qDebug() << "Скопирована дата:" << QString::number(day) << QString::number(month) << QString::number(year);
}

void BirthDate::SetDate(int _year, int _month, int _day) {
    if (!ValidDate(_year, _month, _day)) {
        qWarning() << "Некорректная дата:" << QString::number(_day) << QString::number(_month) << QString::number(_year) << "- дата должна быть валидной и не в будущем";
        qWarning() << "Дата не была изменена";
        return;
    }
    year = _year;
    month = _month;
    day = _day;
    qDebug() << "Дата изменена на:" << QString::number(day) << QString::number(month) << QString::number(year);
}

//getters
QString BirthDate::getDate() const {
    return QString("%1.%2.%3").arg(day).arg(month).arg(year);
}

int BirthDate::getYear() const {
    return year;
}
int BirthDate::getMonth() const {
    return month;\
}
int BirthDate::getDay() const {
    return day;
}

