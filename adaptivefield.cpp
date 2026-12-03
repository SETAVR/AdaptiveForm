#include "adaptivefield.h"
#include <QDebug>
#include <QResizeEvent>

AdaptiveLineEdit::AdaptiveLineEdit(const QString &label, QWidget *parent) : QLineEdit(parent)
{
    setObjectName(label);
    qDebug() << "[CREATE]" << objectName();
}
void AdaptiveLineEdit::setHorizontalPolicy(QSizePolicy::Policy policy)
{
    auto sp = sizePolicy();
    sp.setHorizontalPolicy(policy);
    setSizePolicy(sp);
    updateGeometry();
}
void AdaptiveLineEdit::setVerticalPolicy(QSizePolicy::Policy policy)
{
    auto sp = sizePolicy();
    sp.setVerticalPolicy(policy);
    setSizePolicy(sp);
    updateGeometry();
}
void AdaptiveLineEdit::resizeEvent(QResizeEvent *event)
{
    QLineEdit::resizeEvent(event);
    qDebug() << "[RESIZE]" << objectName() << event->size();
}

AdaptiveTextEdit::AdaptiveTextEdit(const QString &label, QWidget *parent) : QPlainTextEdit(parent)
{
    setObjectName(label);
    qDebug() << "[CREATE]" << objectName();
}
void AdaptiveTextEdit::setHorizontalPolicy(QSizePolicy::Policy policy)
{
    auto sp = sizePolicy();
    sp.setHorizontalPolicy(policy);
    setSizePolicy(sp);
    updateGeometry();
}
void AdaptiveTextEdit::setVerticalPolicy(QSizePolicy::Policy policy)
{
    auto sp = sizePolicy();
    sp.setVerticalPolicy(policy);
    setSizePolicy(sp);
    updateGeometry();
}
void AdaptiveTextEdit::resizeEvent(QResizeEvent *event)
{
    QPlainTextEdit::resizeEvent(event);
    qDebug() << "[RESIZE]" << objectName() << event->size();
}

