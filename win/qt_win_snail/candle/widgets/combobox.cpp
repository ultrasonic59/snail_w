// This file is a part of "Candle" application.
// Copyright 2015-2016 Hayrullin Denis Ravilevich

#include <QDebug>
#include <QKeyEvent>
#include "combobox.h"

ComboBox::ComboBox(QWidget *parent) : QComboBox(parent)
{
}

ComboBox::~ComboBox()
{
}

void ComboBox::storeText()
{
    QString text = this->currentText().trimmed();

    if (text.isEmpty()) {
        return;
    }
    int existing = this->findText(text);
    if (existing >= 0) {
        this->removeItem(existing);
    }
    while (this->count() >= this->maxCount()) {
        this->removeItem(this->count() - 1);
    }
    this->insertItem(0, text);
}

void ComboBox::keyPressEvent(QKeyEvent *e)
{
    QComboBox::keyPressEvent(e);

    if (e->key() == Qt::Key_Return || e->key() == Qt::Key_Enter) {
        emit returnPressed();
    }
}
