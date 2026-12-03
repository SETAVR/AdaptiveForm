#ifndef ADAPTIVEFIELD_H
#define ADAPTIVEFIELD_H
#include <QLineEdit>
#include <QPlainTextEdit>
class QResizeEvent;

// Only virtual event handling: no own Q_OBJECT is needed.
class AdaptiveLineEdit : public QLineEdit
{
public:
    explicit AdaptiveLineEdit(const QString &label, QWidget *parent = nullptr);
    void setHorizontalPolicy(QSizePolicy::Policy policy);
    void setVerticalPolicy(QSizePolicy::Policy policy);
protected:
    void resizeEvent(QResizeEvent *event) override;
};

// Only virtual event handling: no own Q_OBJECT is needed.
class AdaptiveTextEdit : public QPlainTextEdit
{
public:
    explicit AdaptiveTextEdit(const QString &label, QWidget *parent = nullptr);
    void setHorizontalPolicy(QSizePolicy::Policy policy);
    void setVerticalPolicy(QSizePolicy::Policy policy);
protected:
    void resizeEvent(QResizeEvent *event) override;
};

#endif
