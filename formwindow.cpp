#include "formwindow.h"
#include <QCheckBox>
#include <QComboBox>
#include <QDebug>
#include <QFormLayout>
#include <QHBoxLayout>
#include <QIntValidator>
#include <QLabel>
#include <QPushButton>
#include <QResizeEvent>
#include <QVBoxLayout>

FormWindow::FormWindow(QWidget *parent)
    : QWidget(parent), m_name("name"), m_email("email"), m_age("age"), m_description("description")
{
    setWindowTitle(QStringLiteral("Адаптивная анкета — QSizePolicy"));
    resize(560, 620);
    m_root = new QVBoxLayout(this);
    m_root->setObjectName("rootLayout");
    m_root->addWidget(new QLabel(QStringLiteral("<b>Анкета</b>"), this));
    m_form = new QFormLayout;
    m_form->setObjectName("formLayout");
    m_form->setContentsMargins(0, 0, 0, 0);
    m_form->setSpacing(8);
    m_form->setFormAlignment(Qt::AlignTop);
    m_form->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);
    m_root->addLayout(m_form, 1);

    for (auto *field : {&m_name, &m_email}) {
        field->setHorizontalPolicy(QSizePolicy::Expanding);
        field->setVerticalPolicy(QSizePolicy::Fixed);
    }
    m_name.setPlaceholderText(QStringLiteral("Введите имя"));
    m_email.setPlaceholderText("name@example.com");
    m_form->addRow(QStringLiteral("&Имя:"), &m_name);
    m_form->addRow("&Email:", &m_email);
    m_age.setHorizontalPolicy(QSizePolicy::Fixed);
    m_age.setVerticalPolicy(QSizePolicy::Fixed);
    m_age.setPlaceholderText(QStringLiteral("лет"));
    m_age.setValidator(new QIntValidator(0, 130, &m_age));
    m_ageRow = new QHBoxLayout;
    m_ageRow->setContentsMargins(0, 0, 0, 0);
    m_ageRow->addWidget(&m_age);
    m_ageRow->addStretch(1);
    m_form->addRow(QStringLiteral("&Возраст:"), m_ageRow);
    m_country = new QComboBox(this);
    m_country->setObjectName("country");
    m_country->addItems({QStringLiteral("Россия"), QStringLiteral("Беларусь"),
                         QStringLiteral("Казахстан"), QStringLiteral("Другая")});
    m_country->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    m_form->addRow(QStringLiteral("&Страна:"), m_country);
    m_description.setHorizontalPolicy(QSizePolicy::Expanding);
    m_description.setVerticalPolicy(QSizePolicy::Expanding);
    m_description.setPlaceholderText(QStringLiteral("Расскажите о себе…"));
    m_form->addRow(QStringLiteral("&Описание:"), &m_description);
    m_agree = new QCheckBox(QStringLiteral("Я согласен с условиями"), this);
    m_agree->setObjectName("agree");
    m_agree->setSizePolicy(QSizePolicy::Fixed, QSizePolicy::Fixed);
    m_form->addRow(QString(), m_agree);
    m_fields = {&m_name, &m_email, &m_age, m_country, &m_description, m_agree};
    // This spring receives vertical space only when the description is fixed.
    m_root->addStretch(0);

    auto *modes = new QHBoxLayout;
    auto *diagnostics = new QHBoxLayout;
    const auto addButton = [this](QHBoxLayout *row, const QString &text,
                                  const char *name, void (FormWindow::*slot)()) {
        auto *button = new QPushButton(text, this);
        button->setObjectName(name);
        row->addWidget(button);
        connect(button, &QPushButton::clicked, this, slot);
    };
    addButton(modes, QStringLiteral("Компактный"), "compact", &FormWindow::setCompactMode);
    addButton(modes, QStringLiteral("Развёрнутый"), "comfortable", &FormWindow::setComfortableMode);
    addButton(modes, QStringLiteral("Описание: тянуть/фикс."), "descriptionPolicy", &FormWindow::toggleDescriptionPolicy);
    addButton(diagnostics, QStringLiteral("Возраст: фикс./тянуть"), "agePolicy", &FormWindow::toggleAgePolicy);
    addButton(diagnostics, QStringLiteral("Дамп политик"), "policies", &FormWindow::dumpSizePolicies);
    addButton(diagnostics, QStringLiteral("Дамп размеров"), "sizes", &FormWindow::dumpSizes);
    modes->addStretch();
    diagnostics->addStretch();
    m_root->addLayout(modes);
    m_root->addLayout(diagnostics);
    auto *actions = new QHBoxLayout;
    actions->addStretch();
    addButton(actions, QStringLiteral("ОК"), "ok", &FormWindow::onAccept);
    addButton(actions, QStringLiteral("Отмена"), "cancel", &FormWindow::onReject);
    m_root->addLayout(actions);
    setComfortableMode();
    qDebug() << "[INIT] AdaptiveForm ready";
}

void FormWindow::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    qDebug() << "[RESIZE] window" << event->size() << "description" << m_description.size();
}
void FormWindow::setCompactMode()
{
    m_root->setContentsMargins(8, 8, 8, 8);
    m_root->setSpacing(4);
    m_form->setSpacing(4);
    qDebug() << "[MARGIN] compact: margins=8 spacing=4";
}
void FormWindow::setComfortableMode()
{
    m_root->setContentsMargins(24, 24, 24, 24);
    m_root->setSpacing(12);
    m_form->setSpacing(8);
    qDebug() << "[MARGIN] comfortable: margins=24 spacing=12 formSpacing=8";
}
void FormWindow::toggleDescriptionPolicy()
{
    m_descriptionExpanding = !m_descriptionExpanding;
    m_description.setVerticalPolicy(m_descriptionExpanding ? QSizePolicy::Expanding : QSizePolicy::Fixed);
    m_root->setStretch(1, m_descriptionExpanding ? 1 : 0);
    m_root->setStretch(2, m_descriptionExpanding ? 0 : 1);
    qDebug() << "[TOGGLE] description vertical" << policyName(m_description.sizePolicy().verticalPolicy());
}
void FormWindow::toggleAgePolicy()
{
    m_ageExpanding = !m_ageExpanding;
    m_age.setHorizontalPolicy(m_ageExpanding ? QSizePolicy::Expanding : QSizePolicy::Fixed);
    // A positive spacer stretch would otherwise take space away from the field.
    m_ageRow->setStretch(0, m_ageExpanding ? 1 : 0);
    m_ageRow->setStretch(1, m_ageExpanding ? 0 : 1);
    qDebug() << "[TOGGLE] age horizontal" << policyName(m_age.sizePolicy().horizontalPolicy());
}
QString FormWindow::policyName(QSizePolicy::Policy policy)
{
    switch (policy) {
    case QSizePolicy::Fixed: return "Fixed";
    case QSizePolicy::Minimum: return "Minimum";
    case QSizePolicy::Maximum: return "Maximum";
    case QSizePolicy::Preferred: return "Preferred";
    case QSizePolicy::Expanding: return "Expanding";
    case QSizePolicy::MinimumExpanding: return "MinimumExpanding";
    case QSizePolicy::Ignored: return "Ignored";
    }
    return "Other";
}
void FormWindow::dumpSizePolicies()
{
    for (auto *field : m_fields)
        qDebug() << "[POLICY]" << field->objectName()
                 << policyName(field->sizePolicy().horizontalPolicy())
                 << policyName(field->sizePolicy().verticalPolicy());
}
void FormWindow::dumpSizes()
{
    for (auto *field : m_fields)
        qDebug() << "[SIZE]" << field->objectName() << "current" << field->size()
                 << "hint" << field->sizeHint() << "minimumHint" << field->minimumSizeHint();
}
void FormWindow::onAccept()
{
    qDebug() << "[ACTION] OK" << m_name.text() << m_email.text() << m_age.text()
             << m_country->currentText() << m_agree->isChecked();
    close();
}
void FormWindow::onReject()
{
    qDebug() << "[ACTION] Cancel";
    close();
}
