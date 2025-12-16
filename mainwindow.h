#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QListWidget>
#include <QSlider>
#include <QSpinBox>
#include <QPushButton>
#include <QLineEdit>
#include <QRadioButton>
#include <QTextEdit>
#include <QComboBox>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_btnAdd_clicked();
    void on_sliderWidget2_valueChanged(int value);
    void on_spinWidget2_valueChanged(int value);
    void handleNumberButtonClicked();
    void updateActiveWidget();

private:
    Ui::MainWindow *ui;
    void connectNumberButtons();
    void logAction(const QString &message);
};

#endif // MAINWINDOW_H
