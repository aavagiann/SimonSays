#include "widget.h"
#include <QTimer>
#include <QPalette>
#include <QColor>
#include <QStackedWidget>
#include <iostream>
#include <random>
#include <math.h>
#include <algorithm>

Widget::Widget(QWidget *parent)
    : QWidget(parent)
{
    createMembers();
    setupLayouts();
    // makeConnections();
}

void Widget::createMembers()
{
    m_labelOfSteps = new QLabel();
    m_labelOfRecord = new QLabel();
    m_timer = new QTimer();

    m_messageOfRecord = new QMessageBox();
    m_messageOfRecord -> setWindowTitle("Record!");
    m_messageOfRecord -> setText("Congratulations! Let's continue.");//changeble
    m_messageOfRecord -> setIcon(QMessageBox::Information);
    m_messageOfRecord -> setStandardButtons(QMessageBox::Ok);

    m_messageOfLose = new QMessageBox();
    m_messageOfLose -> setWindowTitle("Victory!");
    m_messageOfLose -> setText("Congratulations! Let's continue.");//changeble
    m_messageOfLose -> setIcon(QMessageBox::Information);
    m_messageOfLose -> setStandardButtons(QMessageBox::Ok);

    m_colorOf1stBox = QPalette();
    m_colorOf2ndBox = QPalette();
    m_colorOf3rdBox = QPalette();
    m_colorOf4thBox = QPalette();
    m_colorOf1stBox.setColor(QPalette::Button, QColor(Qt::green));
    m_colorOf2ndBox.setColor(QPalette::Button, QColor(Qt::red));
    m_colorOf3rdBox.setColor(QPalette::Button, QColor(Qt::yellow));
    m_colorOf4thBox.setColor(QPalette::Button, QColor(Qt::blue));

    m_boxes.resize(m_countOfBoxes);
    for(int i = 0; i < m_countOfBoxes; i++)
    {
        m_boxes[i] = new QPushButton("");
        m_boxes[i]->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    }

    m_stackForStepLabel = new QStackedWidget();
}

void Widget::setupLayouts()
{
    QVBoxLayout *mainLayout = new QVBoxLayout();
    m_labelOfRecord->setText("Record: " + QString::number(m_record));
    // m_labelOfRecord->setFixedSize(80, 80);
    mainLayout->addWidget(m_labelOfRecord);

    m_labelOfSteps->setText("Step: " + QString::number(m_steps));
    mainLayout->addWidget(m_labelOfSteps);

    // mainLayout->addWidget(m_labelOfTimer);

    QGridLayout *boxesLayout = new QGridLayout();
    boxesLayout->setSpacing(2*2);

    for(int i = 0; i < m_countOfBoxes; ++i)
    {
        boxesLayout->addWidget(m_boxes[i], i / 2, i % 2);
        // m_stackForStepLabel->addWidget(m_boxes[i]);
    }

    boxesLayout->setSpacing(0);
    m_boxes[0]->setPalette(m_colorOf1stBox);
    m_boxes[1]->setPalette(m_colorOf2ndBox);
    m_boxes[2]->setPalette(m_colorOf3rdBox);
    m_boxes[3]->setPalette(m_colorOf4thBox);

    mainLayout->addLayout(boxesLayout);

    // m_labelOfSteps->setGeometry(10, 10, 10, 10);
    // m_labelOfSteps->setAlignment(Qt::AlignCenter);
    // m_labelOfSteps->setStyleSheet();
    // m_labelOfSteps->raise();

    // m_stackForStepLabel->addWidget(m_labelOfSteps);

    // mainLayout->addWidget(m_stackForStepLabel);

    setLayout(mainLayout);


}
void Widget::makeConnections()
{
    for(int i = 0; i < m_countOfBoxes; ++i)
    {
        QObject::connect(m_boxes[i], &QPushButton::clicked, this, [this, i]
        {
             emit boxButtonClickedSignal(i);
        });
    }
    QObject::connect(this, &Widget::boxButtonClickedSignal, this, &Widget::boxClicked);
}


void Widget::generateRandomStepForSequence()
{
    std::vector<int> v(m_countOfBoxes, 0);
    for(int i = 0; i < m_countOfBoxes; ++i)v[i] = i;

    std::random_device rd;
    std::mt19937 g(rd());
    std::shuffle(v.begin(), v.end(), g);

    // m_indexOfTheNextStep = v[0];
    m_sequenceOfSteps.push_back(v[0]);
}

void Widget::boxClicked(int index)
{
    if(index == m_sequenceOfSteps[m_steps])
    {
        m_steps++;
        if(m_steps == m_round)
        {
            m_round++;
        }
    }
    else
    {
        m_steps = 0;
        m_record = std::max(m_record, m_round);
        m_round = 0;
    }
}

void Widget::checkStep()
{

}

Widget::~Widget() {}
