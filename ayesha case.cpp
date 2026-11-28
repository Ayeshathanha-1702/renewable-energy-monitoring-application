#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <memory>
#include <limits>
#include <stdexcept>

using namespace std;

// Abstract base class: common interface for all energy sources.
class EnergySource
{
private:
    string name;
    double generatedKWh;

protected:
    EnergySource(const string &sourceName, double value)
        : name(sourceName), generatedKWh(value)
    {
        if (value < 0.0)
        {
            throw invalid_argument("Energy generation cannot be negative.");
        }
    }

public:
    virtual ~EnergySource() = default;

    string getName() const
    {
        return name;
    }

    double getRecordedGeneration() const
    {
        return generatedKWh;
    }

    // Runtime polymorphism: derived classes override this function.
    virtual double getGeneration() const = 0;

    virtual void display() const
    {
        cout << left << setw(22) << name
             << right << fixed << setprecision(2)
             << getGeneration() << " kWh\n";
    }
};

// Solar energy source.
class SolarEnergy : public EnergySource
{
private:
    int panelCount;

public:
    SolarEnergy(double generation, int panels)
        : EnergySource("Solar", generation), panelCount(panels)
    {
        if (panels < 0)
        {
            throw invalid_argument("Panel count cannot be negative.");
        }
    }

    double getGeneration() const override
    {
        return getRecordedGeneration();
    }

    int getPanelCount() const
    {
        return panelCount;
    }
};

// Wind energy source.
class WindEnergy : public EnergySource
{
private:
    int turbineCount;

public:
    WindEnergy(double generation, int turbines)
        : EnergySource("Wind", generation), turbineCount(turbines)
    {
        if (turbines < 0)
        {
            throw invalid_argument("Turbine count cannot be negative.");
        }
    }

    double getGeneration() const override
    {
        return getRecordedGeneration();
    }

    int getTurbineCount() const
    {
        return turbineCount;
    }
};

// Hydroelectric energy source.
class HydroEnergy : public EnergySource
{
private:
    double flowRate;

public:
    HydroEnergy(double generation, double flow)
        : EnergySource("Hydro", generation), flowRate(flow)
    {
        if (flow < 0.0)
        {
            throw invalid_argument("Flow rate cannot be negative.");
        }
    }

    double getGeneration() const override
    {
        return getRecordedGeneration();
    }

    double getFlowRate() const
    {
        return flowRate;
    }
};

// Small interface: demonstrates Interface Segregation Principle.
class Reportable
{
public:
    virtual ~Reportable() = default;
    virtual string reportLine() const = 0;
};

// Multiple inheritance: a hybrid object is a SolarEnergy
// and also implements the Reportable interface.
class HybridEnergySystem : public SolarEnergy, public Reportable
{
public:
    HybridEnergySystem(double generation, int panels)
        : SolarEnergy(generation, panels) {}

    string reportLine() const override
    {
        return "Hybrid solar unit: " +
               to_string(getGeneration()) + " kWh";
    }
};

// Stores and validates the consumption reading.
class EnergyConsumer
{
private:
    double consumedKWh;

public:
    EnergyConsumer() : consumedKWh(0.0) {}

    void setConsumption(double value)
    {
        if (value < 0.0)
        {
            throw invalid_argument("Consumption cannot be negative.");
        }
        consumedKWh = value;
    }

    double getConsumption() const
    {
        return consumedKWh;
    }
};

// Responsible for calculations, not user-interface formatting.
class EnergyMonitor
{
private:
    vector<shared_ptr<EnergySource>> sources;
    EnergyConsumer consumer;

public:
    void addSource(const shared_ptr<EnergySource> &source)
    {
        if (source)
        {
            sources.push_back(source);
        }
    }

    void setConsumer(const EnergyConsumer &value)
    {
        consumer = value;
    }

    const vector<shared_ptr<EnergySource>> &getSources() const
    {
        return sources;
    }

    double totalGeneration() const
    {
        double total = 0.0;
        for (const auto &source : sources)
        {
            total += source->getGeneration();
        }
        return total;
    }

    double totalConsumption() const
    {
        return consumer.getConsumption();
    }

    double energyBalance() const
    {
        return totalGeneration() - totalConsumption();
    }

    double coveragePercentage() const
    {
        if (totalConsumption() == 0.0)
        {
            return -1.0; // Not defined; avoids division by zero.
        }
        return (totalGeneration() / totalConsumption()) * 100.0;
    }
};

// Responsible only for displaying the report.
class ReportGenerator
{
public:
    void generateReport(const EnergyMonitor &monitor) const
    {
        cout << "\n========== ENERGY REPORT ==========\n";

        for (const auto &source : monitor.getSources())
        {
            source->display();
        }

        cout << "-----------------------------------\n";
        cout << fixed << setprecision(2);
        cout << "Total generation   : "
             << monitor.totalGeneration() << " kWh\n";
        cout << "Total consumption  : "
             << monitor.totalConsumption() << " kWh\n";
        cout << "Energy balance     : "
             << monitor.energyBalance() << " kWh\n";

        double coverage = monitor.coveragePercentage();
        if (coverage < 0.0)
        {
            cout << "Generation coverage: Not applicable\n";
        }
        else
        {
            cout << "Generation coverage: "
                 << coverage << "%\n";
        }

        if (monitor.energyBalance() > 0.0)
        {
            cout << "Status             : SURPLUS\n";
        }
        else if (monitor.energyBalance() < 0.0)
        {
            cout << "Status             : DEFICIT\n";
        }
        else
        {
            cout << "Status             : BALANCED\n";
        }

        cout << "===================================\n";
    }
};

// Repeats input until a valid non-negative number is entered.
double readNonNegative(const string &prompt)
{
    double value;

    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= 0.0)
        {
            return value;
        }

        cout << "Invalid input. Enter a number greater than or equal to 0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int readNonNegativeInt(const string &prompt)
{
    int value;

    while (true)
    {
        cout << prompt;
        if (cin >> value && value >= 0)
        {
            return value;
        }

        cout << "Invalid input. Enter a whole number greater than or equal to 0.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

int main()
{
    cout << "========================================\n";
    cout << "  RENEWABLE ENERGY MONITORING SYSTEM\n";
    cout << "========================================\n";

    char again = 'y';

    while (again == 'y' || again == 'Y')
    {
        try
        {
            double solar = readNonNegative("Enter Solar generation (kWh): ");
            int panels = readNonNegativeInt("Enter number of solar panels: ");

            double wind = readNonNegative("Enter Wind generation (kWh): ");
            int turbines = readNonNegativeInt("Enter number of wind turbines: ");

            double hydro = readNonNegative("Enter Hydro generation (kWh): ");
            double flow = readNonNegative("Enter hydro flow rate (L/s): ");

            double consumption =
                readNonNegative("Enter energy consumption (kWh): ");

            EnergyMonitor monitor;

            // Store derived objects through base-class pointers.
            monitor.addSource(make_shared<SolarEnergy>(solar, panels));
            monitor.addSource(make_shared<WindEnergy>(wind, turbines));
            monitor.addSource(make_shared<HydroEnergy>(hydro, flow));

            EnergyConsumer consumer;
            consumer.setConsumption(consumption);
            monitor.setConsumer(consumer);

            ReportGenerator report;
            report.generateReport(monitor);

            cout << "\nDo you want another monitoring session? (y/n): ";
            cin >> again;
        }
        catch (const exception &ex)
        {
            cout << "Error: " << ex.what() << "\n";
            again = 'n';
        }
    }

    cout << "\nThank you for using the Renewable Energy "
            "Monitoring Application.\n";
    return 0;
}
