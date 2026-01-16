#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow> //базовый класс для главного окна
#include <QStandardItemModel> //класс для табличного представления данных
#include <QSortFilterProxyModel> //для сортировки и фильтрации
#include "ContactManager.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

    Ui::MainWindow *ui; //указатель на сгенерированный интерфейс (ui-файл)
    ContactManager contactManager;
    QStandardItemModel *model; //модель данных для хранения информации о контактах в табличном виде
    QSortFilterProxyModel *proxyModel; //для реализации сортировки и фильтрации таблицы
    int currentIndex; //индекс текущего выбранного контакта

    void updateTable(); //обновляет таблицу всеми контактами из contactManager
    void clearForm(); //очищает все поля формы ввода
    bool validateForm(); //проверяет корректность данных в форме ввода
    void fillFormFromContact(const Contact& contact); //заполняет форму данными из переданного контакта
    //void setupTableSorting();

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_addButton_clicked(); //обработчик нажатия кнопки "Добавить"
    void on_editButton_clicked(); //обработчик нажатия кнопки "Редактировать"
    void on_deleteButton_clicked(); //обработчик нажатия кнопки "Удалить"
    void on_searchButton_clicked(); //обработчик нажатия кнопки "Поиск"
    void on_tableView_clicked(const QModelIndex &index); //заполняет форму данными выбранного контакта
    void on_clearButton_clicked(); //очищает форму поиска и восстанавливает полный список контактов
    void on_searchEdit_textChanged(const QString &text); //выполняет автоматический поиск при вводе
    void updateTableWithContacts(const QVector<Contact>& contacts); //используется для отображения результатов поиска

};

#endif // MAINWINDOW_H
