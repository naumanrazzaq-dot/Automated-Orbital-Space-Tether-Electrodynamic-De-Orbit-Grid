#include <iostream>
#include <string>
#include <iomanip>
#include <exception>

using namespace std;

class TetherSnapException : public exception {
private:
    string faultMessage;

public:
    TetherSnapException(string msg) : faultMessage(msg) {}

    const char* what() const noexcept override {
        return faultMessage.c_str();
    }
};

template <typename T>
class VoltageDriftWindow {
private:
    T samples[3];
    int count;

public:
    VoltageDriftWindow() : count(0) {}

    void recordSample(T val) {
        if (count < 3) {
            samples[count++] = val;
        }
    }

    T getPeakVoltage() const {
        if (count == 0) {
            return 0;
        }
        T peak = samples[0];
        for (int i = 1; i < count; i++) {
            if (samples[i] > peak) {
                peak = samples[i];
            }
        }
        return peak;
    }
};

class GroundTelemetryStation {
private:
    string stationCode;
    double passWindowMinutes;

public:
    GroundTelemetryStation(string code, double minutes)
        : stationCode(code), passWindowMinutes(minutes) {}

    void reportPassWindow() const {
        cout << "Downlink locked with Ground Station [" << stationCode << "] (Pass Window: "
             << fixed << setprecision(1) << passWindowMinutes << " min)." << endl;
    }
};

class HollowCathodeEmitter {
private:
    double xenonFlowSccm;

public:
    HollowCathodeEmitter(double flow) : xenonFlowSccm(flow) {}

    void verifyPlasmaContactor() const {
        if (xenonFlowSccm < 4.5) {
            throw TetherSnapException("PLASMA CONTACTOR FAULT: Xenon gas flow dropped below 4.5 sccm.");
        }
        cout << "Hollow cathode plasma contactor emitting at " << fixed << setprecision(1)
             << xenonFlowSccm << " sccm Xenon." << endl;
    }
};

class ElectrodynamicSatellite {
protected:
    string satID;
    bool tetherDeployed;

public:
    static int activeSatellites;

    ElectrodynamicSatellite(string id) : satID(id), tetherDeployed(true) {
        activeSatellites++;
    }

    virtual ~ElectrodynamicSatellite() {
        activeSatellites--;
    }

    virtual void runLorentzDragCycle() = 0;

    friend class OrbitalFlightDirector;

    friend ostream& operator<<(ostream& out, const ElectrodynamicSatellite& sat) {
        out << "[EDT Satellite: " << sat.satID << " | Tether: " << (sat.tetherDeployed ? "DEPLOYED" : "SEVERED") << "]";
        return out;
    }
};

int ElectrodynamicSatellite::activeSatellites = 0;

class ConductingTapeModule : virtual public ElectrodynamicSatellite {
protected:
    double tetherTensionNewtons;

public:
    ConductingTapeModule(string id, double tension) : ElectrodynamicSatellite(id), tetherTensionNewtons(tension) {}

    void checkTapeIntegrity() {
        if (tetherTensionNewtons > 18.0) {
            throw TetherSnapException("TENSILE RUPTURE RISK: Aluminum tape load exceeded 18.0 N limit.");
        }
        cout << "Bare aluminum tether [" << satID << "] axial tension: " << tetherTensionNewtons << " N." << endl;
    }
};

class GeomagneticInductionModule : virtual public ElectrodynamicSatellite {
protected:
    double inducedCurrentAmps;

public:
    GeomagneticInductionModule(string id, double amps) : ElectrodynamicSatellite(id), inducedCurrentAmps(amps) {}

    void measureLorentzCurrent() {
        if (inducedCurrentAmps < 1.2) {
            throw TetherSnapException("LOW DRAG FAULT: Geomagnetic induced current below 1.2 A threshold.");
        }
        cout << "Geomagnetic induction loop [" << satID << "] generating " << inducedCurrentAmps << " A current." << endl;
    }
};

class DeOrbitTetherCraft : public ConductingTapeModule, public GeomagneticInductionModule {
private:
    HollowCathodeEmitter cathode;
    GroundTelemetryStation* groundStation;
    VoltageDriftWindow<double> emfLogVolts;
    double altitudeDropKmDay;

public:
    DeOrbitTetherCraft(string id, double tensionN, double currentAmps, double xenonSccm, GroundTelemetryStation* station, double dropKm)
        : ElectrodynamicSatellite(id),
          ConductingTapeModule(id, tensionN),
          GeomagneticInductionModule(id, currentAmps),
          cathode(xenonSccm),
          groundStation(station),
          altitudeDropKmDay(dropKm) {
        emfLogVolts.recordSample(415.0);
        emfLogVolts.recordSample(462.5);
        emfLogVolts.recordSample(438.0);
    }

    ~DeOrbitTetherCraft() {
        cout << "Satellite " << satID << " pyrotechnic cutter fired and tether detached." << endl;
    }

    bool operator>(const DeOrbitTetherCraft& other) const {
        return this->altitudeDropKmDay > other.altitudeDropKmDay;
    }

    void runLorentzDragCycle() override {
        cout << "\n--- Electrodynamic Tether Telemetry: " << *this << " ---" << endl;
        if (groundStation != nullptr) {
            groundStation->reportPassWindow();
        }
        cathode.verifyPlasmaContactor();
        checkTapeIntegrity();
        measureLorentzCurrent();
        cout << "Peak Induced Motional EMF: " << fixed << setprecision(1) << emfLogVolts.getPeakVoltage() << " V" << endl;
        cout << "Orbital Decay Rate: " << setprecision(2) << altitudeDropKmDay << " km/day" << endl;
    }
};

class OrbitalFlightDirector {
public:
    void severTetherPyro(ElectrodynamicSatellite& sat) {
        sat.tetherDeployed = false;
        cout << "Flight Director Override -> Pyrotechnic tether release triggered on " << sat.satID << endl;
    }
};

int main() {
    GroundTelemetryStation kirunaStation("ESRANGE-KIRUNA-02", 11.5);

    DeOrbitTetherCraft* craftAlpha = new DeOrbitTetherCraft("EDT-TERMINATOR-01", 11.4, 2.85, 6.2, &kirunaStation, 14.80);
    DeOrbitTetherCraft* craftBeta = new DeOrbitTetherCraft("EDT-TERMINATOR-02", 21.5, 2.40, 5.8, &kirunaStation, 11.25);

    ElectrodynamicSatellite* deOrbitFleet[2] = { craftAlpha, craftBeta };

    for (int i = 0; i < 2; i++) {
        try {
            deOrbitFleet[i]->runLorentzDragCycle();
        } catch (const TetherSnapException& e) {
            cout << "EXCEPTION CAUGHT -> " << e.what() << endl;
        }
    }

    if (*craftAlpha > *craftBeta) {
        cout << "\nDe-Orbit Benchmark: EDT-TERMINATOR-01 achieves faster Lorentz orbital decay." << endl;
    }

    OrbitalFlightDirector director;
    director.severTetherPyro(*craftAlpha);

    cout << "\nActive Electrodynamic Satellites: " << ElectrodynamicSatellite::activeSatellites << endl;

    for (int i = 0; i < 2; i++) {
        delete deOrbitFleet[i];
    }

    cout << "Active Satellites After Re-Entry: " << ElectrodynamicSatellite::activeSatellites << endl;

    return 0;
}
