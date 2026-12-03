#ifndef FORMWINDOW_H
#define FORMWINDOW_H
#include <QWidget>
#include "adaptivefield.h"
class QFormLayout;
class QVBoxLayout;
class QHBoxLayout;
class QComboBox;
class QCheckBox;

class FormWindow : public QWidget
{
    Q_OBJECT
public:
    explicit FormWindow(QWidget *parent = nullptr);
protected:
    void resizeEvent(QResizeEvent *event) override;
private slots:
    void setCompactMode();
    void setComfortableMode();
    void toggleDescriptionPolicy();
    void toggleAgePolicy();
    void dumpSizePolicies();
    void dumpSizes();
    void onAccept();
    void onReject();
private:
    static QString policyName(QSizePolicy::Policy policy);
    AdaptiveLineEdit m_name, m_email, m_age;
    AdaptiveTextEdit m_description;
    QComboBox *m_country;
    QCheckBox *m_agree;
    QVBoxLayout *m_root;
    QFormLayout *m_form;
    QHBoxLayout *m_ageRow;
    QList<QWidget *> m_fields;
    bool m_descriptionExpanding = true;
    bool m_ageExpanding = false;
};
#endif
