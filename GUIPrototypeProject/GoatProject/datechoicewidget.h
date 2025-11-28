#ifndef DATECHOICEWIDGET_H
#define DATECHOICEWIDGET_H

#include <QWidget>
#include <QLabel>
#include <QDialog>
#include <QCalendarWidget>

class DateChoiceWidget : public QWidget
{
    Q_OBJECT
public:
    explicit DateChoiceWidget(QWidget *parent = nullptr);

    QDate chosenDate() const;

signals:
    void dateChanged();

public slots:
    void displayDate(QDate date);

private slots:
    void openCalendar();
    void dateChoiceChanged();

private:
    QLabel* date_label_ = nullptr;
    QDialog* calendar_dialog_ = nullptr;
    QCalendarWidget* calendar_ = nullptr;
};

#endif // DATECHOICEWIDGET_H
