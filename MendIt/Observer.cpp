#include "Observer.h"

void DeliveryStatus::setStatus(std::string status)
{
    m_status = status;
    this->notifyObservers();
}

void DeliveryStatus::removeObserver(Observer* o)
{
    auto it = std::find(m_observers.begin(), m_observers.end(), o);
    if (it != m_observers.end())
    {
        m_observers.erase(it);
    }
}

void DeliveryStatus::notifyObservers()
{
    for (Observer* o : m_observers)
    {
        o->update(m_status);
    }
}