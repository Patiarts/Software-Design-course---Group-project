#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include "datechoicewidget.h"

DateChoiceWidget::DateChoiceWidget(QWidget *parent)
    : QWidget{parent}
{
    QHBoxLayout* hbox = new QHBoxLayout(this);

    date_label_ = new QLabel(this);
    date_label_->setText("Date: 0000-00-00");
    hbox->addWidget(date_label_);

    QPushButton* set_date_button = new QPushButton(this);
    set_date_button->setText("Set");
    hbox->addWidget(set_date_button);
    connect(set_date_button, &QPushButton::pressed, this, &DateChoiceWidget::openCalendar);

    calendar_dialog_ = new QDialog(this);
    calendar_ = new QCalendarWidget(calendar_dialog_);
    calendar_dialog_->setFixedSize(calendar_->sizeHint());
    connect(calendar_, &QCalendarWidget::selectionChanged, this, &DateChoiceWidget::dateChoiceChanged);
    dateChoiceChanged();
}

QDate DateChoiceWidget::chosenDate() const
{
    return calendar_->selectedDate();
}

void DateChoiceWidget::displayDate(QDate date)
{
    date_label_->setText("Date: " + date.toString(Qt::ISODate));
    if(calendar_->selectedDate() != date) calendar_->setSelectedDate(date);
}

void DateChoiceWidget::openCalendar()
{
    calendar_dialog_->open();
}

void DateChoiceWidget::dateChoiceChanged()
{
    date_label_->setText("Date: " + calendar_->selectedDate().toString(Qt::ISODate));
    emit dateChanged();
}
