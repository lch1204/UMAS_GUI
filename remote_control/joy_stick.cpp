#include "joy_stick.h"
#include <QTimer>
#include <QElapsedTimer>
#include <QRandomGenerator>
#include <QDebug>
#include "SFML/Window/Joystick.hpp"




JoyStick::JoyStick(QObject *parent) : RemoteControl()
{
    Q_UNUSED(parent);

    id = 0;
    int periodUpdateMsec = 80;
    int updperde = 150;

    updateTimer = new QTimer(this);
    updateTimer2 = new QTimer(this);
    connect(updateTimer, &QTimer::timeout, this, &JoyStick::updateImpact);
    updateTimer->start(periodUpdateMsec);
    updateTimer2->start(updperde);

    // Назначение осей и кнопок
    impactAxisMarch = sf::Joystick::Y;
    impactAxisMarch = sf::Joystick::Y;
    impactAxisDepth = sf::Joystick::Z;
    impactAxisRoll = sf::Joystick::PovX;
    impactAxisPitch = sf::Joystick::PovY;
    impactAxisYaw = sf::Joystick::R;
    impactAxisLag = sf::Joystick::X;
    impactButtonGripping = 0;
    impactButtonOpening = 5;
    impactButtonRotmanrt = 1;
    impactButtonRotmanlf = 2;
    falseDepthplus = 8;
    falseDepthminus = 9;
    powoff = 10;


}

JoyStick::~JoyStick()
{
}

void JoyStick::updateImpact() {
    sf::Joystick::update();
    DataAH127C imuData = getImuData();

    if (sf::Joystick::isConnected(id)) {
        setMarch(-sf::Joystick::getAxisPosition(id, impactAxisMarch)/2);
        setLag(sf::Joystick::getAxisPosition(id, impactAxisLag)/2);
//        setDepth(3*sf::Joystick::getAxisPosition(id, impactAxisDepth)/4);
        setRoll(sf::Joystick::getAxisPosition(id, impactAxisRoll)/4);
        setPitch(sf::Joystick::getAxisPosition(id, impactAxisPitch)/10);
        setYaw((sf::Joystick::getAxisPosition(id, impactAxisYaw)/4));
    }
}

