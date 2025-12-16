#include "mainwindow.h"
#include "ui_mainwindow.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    // Connect slider and spinbox
    connect(ui->sliderWidget2, &QSlider::valueChanged, this, &MainWindow::on_sliderWidget2_valueChanged);
    connect(ui->spinWidget2, QOverload<int>::of(&QSpinBox::valueChanged), this, &MainWindow::on_spinWidget2_valueChanged);

    // Connect radio buttons
    connect(ui->rbWidget1, &QRadioButton::toggled, this, &MainWindow::updateActiveWidget);
    connect(ui->rbWidget2, &QRadioButton::toggled, this, &MainWindow::updateActiveWidget);
    connect(ui->rbWidget3, &QRadioButton::toggled, this, &MainWindow::updateActiveWidget);

    // Connect number buttons
    connectNumberButtons();

    // Default state
    ui->rbWidget1->setChecked(true);
    updateActiveWidget();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::on_btnAdd_clicked()
{
    QString col1 = ui->lineColumn1->text();
    QString col2 = ui->lineColumn2->text();

    if (!col1.isEmpty() || !col2.isEmpty()) {
        ui->listWidget->addItem(col1 + " , " + col2);
        logAction("Added item: " + col1 + " , " + col2);
        ui->lineColumn1->clear();
        ui->lineColumn2->clear();
    }
}

void MainWindow::on_sliderWidget2_valueChanged(int value)
{
    ui->spinWidget2->setValue(value);
    logAction(QString("Slider changed to %1").arg(value));
}

void MainWindow::on_spinWidget2_valueChanged(int value)
{
    ui->sliderWidget2->setValue(value);
    logAction(QString("SpinBox changed to %1").arg(value));
}

void MainWindow::handleNumberButtonClicked()
{
    QPushButton *btn = qobject_cast<QPushButton*>(sender());
    if (btn)
    {
        ui->lineWidget3->insert(btn->text());
        logAction("Pressed number: " + btn->text());
    }
}

void MainWindow::connectNumberButtons()
{
    QList<QPushButton*> btnList = { ui->btn1, ui->btn2, ui->btn3, ui->btn4, ui->btn5, ui->btn6, ui->btn7, ui->btn8, ui->btn9 };
    for (auto *btn : btnList)
        connect(btn, &QPushButton::clicked, this, &MainWindow::handleNumberButtonClicked);
}

void MainWindow::updateActiveWidget()
{
    ui->groupWidget1->setEnabled(ui->rbWidget1->isChecked());
    ui->groupWidget2->setEnabled(ui->rbWidget2->isChecked());
    ui->groupWidget3->setEnabled(ui->rbWidget3->isChecked());
}

void MainWindow::logAction(const QString &message)
{
    ui->textOutput->append(message);
}
