#ifndef OBSERVER_H
#define OBSERVER_H

#include "Includes.h"

class Observer
{
public:
    virtual ~Observer() = default;
    virtual void update(std::string status) = 0;
};

class Subject
{
public:
    virtual ~Subject() = default;
    virtual void registerObserver(class Observer* o) = 0;
    virtual void removeObserver(class Observer* o) = 0;
    virtual void notifyObservers() = 0;
};

// DeliveryStatus is the Subject (Used to set the status of the order)
class DeliveryStatus : public Subject
{
private:
    std::vector<Observer*> m_observers;
    std::string m_status;

public:
    void setStatus(std::string status);
    std::string getStatus() { return m_status; }
    void registerObserver(Observer* o) override { m_observers.push_back(o); }
    void removeObserver(Observer* o) override;
    void notifyObservers() override;
};

// OverTheCounterDelivery and OnlineDelivery are Observers (Used to display the status of the order)
// OverTheCounter is used to display orders made in store
// Online is used to display orders made online
class OverTheCounterDelivery : public Observer
{
private:
    std::string m_branch;

public:
    OverTheCounterDelivery(std::string branch) : m_branch(branch){}

    void update(std::string status) override
    {
        std::cout << "Order status for " << m_branch << " branch: " << status << std::endl;
    }
};

class OnlineDelivery : public Observer
{
private:
    std::string m_email;

public:
    OnlineDelivery(std::string email) : m_email(email){}

    void update(std::string status) override
    {
        std::cout << "Order status for " << m_email << ": " << status << std::endl;
    }
};

#endif // OBSERVER_H