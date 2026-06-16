#include <iostream>
#include <string>
#include <vector>
#include <fstream>

class Observer
{
public:
    virtual ~Observer() = default;
    virtual void onWarning(const std::string& message) {}
    virtual void onError(const std::string& message) {}
    virtual void onFatalError(const std::string& message) {}
};

class WarningObs : public Observer
{
public:
    void onWarning(const std::string& message) override
    {
        std::cout << "Warning: " << message << std::endl;
    }
};

class ErrorObs : public Observer
{
public:
    explicit ErrorObs(const std::string& path) : filePath(path) {}
    void onError(const std::string& message) override
    {
        std::ofstream fout(filePath, std::ios::app);
        if (fout.is_open())
        {
            fout << "Error: " << message << std::endl;
            fout.close();
        }
    }
private:
    std::string filePath;
};

class FatalErrorObs : public Observer
{
public:
    explicit FatalErrorObs(const std::string& path) : filePath(path) {}
    void onFatalError(const std::string& message)
    {
        std::cout << "Fatal Error: " << message << std::endl;
        std::ofstream fout(filePath, std::ios::app);
        if (fout.is_open())
        {
            fout << "Fatal Error: " << message << std::endl;
            fout.close();
        }
    }
private:
    std::string filePath;
};


class Observed
{
public:
    void warning(const std::string& message) const
    {
        for (auto& el : observers_)
            el->onWarning(message);
    }
    void error(const std::string& message) const
    {
        for (auto& el : observers_)
            el->onError(message);
    }
    void fatalError(const std::string& message) const
    {
        for (auto& el : observers_)
            el->onFatalError(message);
    }
    void AddObserver(Observer* obs)
    {
        observers_.push_back(obs);
    }
    void RemoveObserver (Observer* obs)
    {
        observers_.erase(std::remove(observers_.begin(), observers_.end(), obs));    
    }

private:
    std::vector<Observer*> observers_;
};

int main()
{
    Observed subject;

    WarningObs warnObj;
    ErrorObs errObj("errors.txt");
    FatalErrorObs fatalerrobj("fatal_errors.txt");

    subject.AddObserver(std::addressof(warnObj));
    subject.AddObserver(std::addressof(errObj));
    subject.AddObserver(std::addressof(fatalerrobj));

    subject.warning("wrong argument");
    subject.error("division by 0");
    subject.fatalError("such file doesn't exist");


    return EXIT_SUCCESS;
}
