#ifndef WIDGET_H
#define WIDGET_H

#include <QWidget>
#include <QVBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QMessageBox>
#include <QVector>
#include <QGridLayout>
#include <QIntegerForSize>
#include <vector>
#include <QStackedLayout>
#include <QSpinBox>
#include <QFrame>
#include <QStackedWidget>

class Widget : public QWidget
{
    Q_OBJECT

public:
    Widget(QWidget *parent = nullptr);
    ~Widget();

private:
    void createMembers();
    void setupLayouts();
    void makeConnections();

    // void generateRandomSequence();
    void checkStep();
    void checkRecord();

    void generateRandomStepForSequence();
private:
    const int                 m_countOfBoxes = 4;
    int                       m_steps = 0;
    int                       m_round = 1;
    int                       m_record = 0;
    int                       m_indexOfTheNextStep;
    QLabel                   *m_labelOfSteps = nullptr;
    QLabel                   *m_labelOfRecord = nullptr;
    QLabel                   *m_labelOfTimer = nullptr;
    QTimer                   *m_timer;
    // QFrame
    QMessageBox              *m_messageOfRecord = nullptr;
    QMessageBox              *m_messageOfLose = nullptr;
    QPalette                  m_colorOf1stBox;
    QPalette                  m_colorOf2ndBox;
    QPalette                  m_colorOf3rdBox;
    QPalette                  m_colorOf4thBox;
    QStackedWidget           *m_stackForStepLabel;
    std::vector<QPushButton*> m_boxes;
    std::vector<int>          m_sequenceOfSteps;

signals:
    void boxButtonClickedSignal(int index);

private slots:
    void boxClicked(int index);


};
#endif // WIDGET_H
