#include "Observer.h"

// Used to set the status of the order
void DeliveryStatus::setStatus(std::string status)
{
    m_status = status;
    this->notifyObservers();
}

// Remove an observer from the subscribers list
void DeliveryStatus::removeObserver(Observer* o)
{
    auto it = std::find(m_observers.begin(), m_observers.end(), o);
    if (it != m_observers.end())
    {
        m_observers.erase(it);
    }
}

// Notify all the observers of the status change
void DeliveryStatus::notifyObservers()
{
    for (Observer* o : m_observers)
    {
        o->update(m_status);
    }
}