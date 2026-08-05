#ifndef LAB8_9_OBSERVER_H
#define LAB8_9_OBSERVER_H

#include <vector>
#include <algorithm>

class Observer {
public:
    virtual void update() = 0;
    virtual ~Observer() = default;
};

class Observable {
private:
    std::vector<Observer*> observers;

public:
    void addObserver(Observer* obs) {
        observers.push_back(obs);
    }

    void removeObserver(Observer* obs) {
        observers.erase(std::remove(observers.begin(), observers.end(), obs), observers.end());
    }

protected:
    void notifyObservers() {
        for (auto obs : observers) {
            obs->update();
        }
    }
};

#endif //LAB8_9_OBSERVER_H
