# Лабораторная работа № 4

**Дисциплина:** Основы кроссплатформенного программирования<br>
**Тема:** Размерные политики и адаптивные интерфейсы в Qt Widgets<br>
**Выполнил:** Кудаев Максим Сергеевич<br>
**Группа:** ПИЖ-б-о-24-1<br>
**Дата:** 3 декабря 2026 года<br>
**Репозиторий:** [SETAVR/AdaptiveForm](https://github.com/SETAVR/AdaptiveForm)

## Цель работы

Изучить механизм размерных политик QSizePolicy, научиться управлять распределением свободного пространства в layout с помощью addStretch(), задавать внутренние отступы и зазоры через setContentsMargins() / setSpacing() и на этой основе строить адаптивные интерфейсы, которые корректно меняют размер и компоновку при растяжении и сжатии окна.

## Постановка задачи

Создать приложение **AdaptiveForm**: анкету на QFormLayout с именем, email, возрастом, страной, описанием и согласием. Имя и email растягиваются по ширине, описание — по обеим осям, возраст первоначально имеет фиксированную ширину. Реализовать переключение политик описания и возраста, компактные и развёрнутые отступы, дампы политик и размеров. Кнопки действий прижать вправо через addStretch(). Адаптивные поля должны логировать resizeEvent().

## Теоретическое обоснование

Layout размещает виджеты на основании sizeHint(), minimumSizeHint(), ограничений размера, QSizePolicy и stretch-факторов. sizeHint() задаёт желательный размер, minimumSizeHint() — рекомендуемый минимальный. Явный нижний предел задаётся через setMinimumSize(). Горизонтальная и вертикальная политики независимы.

| Политика | Поведение относительно sizeHint() |
| --- | --- |
| Fixed | Не стремится ни расти, ни сжиматься |
| Minimum | Размер-подсказка служит минимумом; рост разрешён |
| Maximum | Размер-подсказка служит максимумом; сжатие разрешено |
| Preferred | Допускаются рост и сжатие |
| Expanding | Допускаются рост и сжатие, виджет запрашивает свободное место |
| MinimumExpanding | Запрашивает свободное место без сжатия ниже подсказки |
| Ignored | Размер-подсказка игнорируется; явные ограничения размера сохраняются |

ControlType описывает тип элемента для стиля, а не отдельный режим растяжения. Методы смены одной политики в адаптивных полях сохраняют остальные параметры QSizePolicy.

addStretch() создаёт растягиваемую пружину. При положительных stretch-факторах распределение свободного места зависит от их соотношения. addSpacing() добавляет постоянный зазор, addSpacerItem() позволяет явно задать размер и политики spacer. Пружина может конкурировать с растягиваемым полем, поэтому при переключении возраста меняются и stretch-факторы его строки.

setContentsMargins() задаёт отступы от границ контейнера, setSpacing() — расстояние между элементами. У вложенного layout свои настройки: в QFormLayout отступы обнулены, чтобы не получить двойную рамку пустого места. QFormLayout создаёт строки «подпись: поле»; политика AllNonFixedFieldsGrow разрешает рост нефиксированных полей.

AdaptiveLineEdit и AdaptiveTextEdit переопределяют resizeEvent(), вызывают базовую реализацию и записывают новый размер в журнал. Для обычного виртуального переопределения Q_OBJECT не нужен. FormWindow объявляет собственные слоты и содержит Q_OBJECT.

## Сборка и запуск

Откройте `AdaptiveForm.pro` в Qt Creator, выберите Desktop kit с Qt Widgets и C++17, соберите и запустите приложение. Интерфейс создаётся кодом, без `.ui`. Журнал доступен в Application Output.

В терминале выбранного Qt-комплекта из корня проекта:

```sh
mkdir build
cd build
qmake ../AdaptiveForm.pro
make
./AdaptiveForm
```

В Windows с MinGW используется `mingw32-make`, с MSVC — `nmake` в Developer Command Prompt. Для release-сборки MSVC приложение находится в `build/release/AdaptiveForm.exe`. При запуске вне Qt Creator каталог `bin` Qt должен быть в PATH.

## Кнопки и режимы

| Кнопка | Действие |
| --- | --- |
| Компактный | Внешние отступы 8, зазоры 4 пикселя |
| Развёрнутый | Внешние отступы 24, зазор основного layout 12, формы 8 пикселей |
| Описание: тянуть/фикс. | Переключает вертикальную политику Expanding / Fixed |
| Возраст: фикс./тянуть | Переключает горизонтальную политику Fixed / Expanding |
| Дамп политик | Выводит горизонтальную и вертикальную политики всех шести полей |
| Дамп размеров | Выводит текущие размеры, sizeHint и minimumSizeHint |
| ОК | Выводит введённые данные в журнал и закрывает окно |
| Отмена | Закрывает окно без обработки данных |

## Листинг кода с комментариями

<details>
<summary>AdaptiveForm.pro</summary>

```qmake
QT += widgets
CONFIG += c++17 console
CONFIG -= app_bundle
TARGET = AdaptiveForm
TEMPLATE = app
SOURCES += main.cpp adaptivefield.cpp formwindow.cpp
HEADERS += adaptivefield.h formwindow.h
msvc:QMAKE_CXXFLAGS += /utf-8
```

</details>

<details>
<summary>adaptivefield.h</summary>

```cpp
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
```

</details>

<details>
<summary>adaptivefield.cpp</summary>

```cpp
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
```

</details>

<details>
<summary>formwindow.h</summary>

```cpp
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
```

</details>

<details>
<summary>formwindow.cpp</summary>

```cpp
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
    m_form->addRow(QStringLiteral("Возраст:"), m_ageRow);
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
```

</details>

<details>
<summary>main.cpp</summary>

```cpp
#include <QApplication>
#include "formwindow.h"
int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    FormWindow window;
    window.show();
    return app.exec();
}
```

</details>

## Пример работы

Приложение собрано и проверено с Qt 6.8.3 и MSVC x64 на Windows 10. Проверены рост полей при изменении размера окна, обе политики описания и возраста, отступы, сохранение ширины кнопок, валидатор возраста и закрытие через ОК/Отмена. [Фактический журнал проверки](docs/session.txt).

| Действие | Результат |
| --- | --- |
| Запуск | Развёрнутые отступы, короткий возраст, растягиваемое описание |
| Увеличение ширины окна | Имя, email и описание растут; возраст в Fixed сохраняет ширину |
| Увеличение высоты окна | Описание увеличивается; однострочные поля сохраняют высоту |
| Компактный / Развёрнутый | Меняются отступы и зазоры |
| Описание → Fixed и увеличение высоты | Высота описания сохраняется, остаток получает пружина |
| Описание → Expanding | Описание снова занимает свободное место |
| Возраст → Expanding и увеличение ширины | Возраст растёт; после возврата в Fixed становится коротким |
| Дамп политик / размеров | Журнал показывает настройки и измеренную геометрию |
| ОК / Отмена | Окно закрывается, соответствующее действие отражается в журнале |

**Начальное окно:**

![Развёрнутый режим анкеты](docs/01_initial.png)

**Окно растянуто по ширине и высоте:**

![Растянутые поля и короткий возраст](docs/02_expanded.png)

**Компактные отступы:**

![Анкета в компактном режиме](docs/03_compact.png)

Фрагменты фактического журнала:

```text
[RESIZE] window QSize(560, 620) description QSize(446, 278)
[RESIZE] "description" QSize(444, 276)
[POLICY] "age" "Fixed" "Fixed"
[SIZE] "description" current QSize(726, 458) hint QSize(256, 192) minimumHint QSize(70, 70)
[MARGIN] compact: margins=8 spacing=4
[TOGGLE] age horizontal "Expanding"
```

## Разбор ошибок и решений

1. **Возраст не растёт из-за пружины.** Одного Expanding недостаточно, если соседняя пружина имеет положительный stretch. При переключении в Expanding поле получает stretch 1, пружина — 0; в Fixed возвращается обратное распределение.
2. **Описание в Fixed оставляет лишнее место внутри формы.** Свободное место нужно направить растягиваемому элементу. В режиме Fixed оно передаётся отдельной вертикальной пружине; при Expanding снова растягивается форма. Вложенная форма выровнена по верхнему краю.
3. **Вложенные отступы и широкая панель ограничивают сжатие.** Внутренние margins формы обнулены, а управляющие кнопки размещены в двух рядах с пружинами справа. Общие внешние отступы задаются в основном layout, зазор формы — отдельно.

## Вывод

Создана адаптивная анкета с переключаемыми QSizePolicy, управляемыми отступами и пружинами. Проверено, какие поля растут по каждой оси и куда переходит свободное место после смены политики. Дампы и resizeEvent позволяют подтвердить поведение измерениями, а не только визуально.

## Контрольные вопросы и ответы

### 1. Как заставить поле ввода тянуться по ширине вместе с окном?

Задать горизонтальную политику Expanding, поместить поле в layout и не ограничивать его максимальную ширину. Учитывать политику роста QFormLayout и stretch соседних элементов.

### 2. Как прижать кнопки «ОК / Отмена» к правому краю, чтобы они не растянулись на всю ширину?

Разместить их в QHBoxLayout, добавив addStretch() перед кнопками. Пружина займёт свободное место слева.

### 3. Как задать между двумя группами виджетов зазор, который растёт вместе с окном, а как — фиксированный?

Для растущего зазора использовать addStretch(), для постоянного — addSpacing(px). Через addSpacerItem() можно явно настроить обе оси пружины.

### 4. Как задать виджету размер, ниже которого layout его не сожмёт?

Вызвать setMinimumSize(), setMinimumWidth() или setMinimumHeight(). Это явное ограничение, в отличие от рекомендательных подсказок размера.

### 5. Как уменьшить отступы от краёв окна до содержимого?

Вызвать setContentsMargins() у layout окна с меньшими значениями для четырёх сторон.

### 6. Как убрать двойные отступы, когда форма вложена в основной layout?

Установить у вложенного QFormLayout margins (0, 0, 0, 0), а внешние отступы задавать в основном layout.

### 7. Как построить двухколоночную форму «подпись: поле»?

Использовать QFormLayout и addRow(текстПодписи, поле). В качестве поля строки также можно передать layout.

### 8. Как в такой форме оставить одно поле коротким, а остальные — тянущимися?

Остальным задать Expanding. Короткому полю — Fixed и строку QHBoxLayout с пружиной после поля. В QFormLayout разрешить рост нефиксированных полей.

### 9. Как поменять политику виджета «на лету» и чтобы эффект наступил сразу?

Получить текущую sizePolicy(), изменить нужную ось, вызвать setSizePolicy() и updateGeometry(). При наличии конкурирующих пружин также скорректировать их stretch. Layout обработает запрос пересчёта через события.

### 10. Как заставить многострочное поле расти по высоте вместе с окном?

Задать вертикальную политику Expanding и выделить растягиваемому layout место в основном контейнере. Не задавать фиксированную высоту и не отдавать весь избыток соседней пружине.

### 11. Как в логе убедиться, что конкретное поле реально меняется при растяжении окна?

Переопределить resizeEvent(), вызвать базовую реализацию и вывести objectName() и event->size(). Сравнить значения до и после изменения окна.

### 12. Как вывести текущие политики и размеры всех полей, чтобы отладить вёрстку?

Сохранить список указателей на поля и перебрать его. Для каждого вывести horizontalPolicy(), verticalPolicy(), size(), sizeHint() и minimumSizeHint(). В приложении это делают кнопки дампов.
