#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;

struct device {
    string name;
    vector<int> outs; //in lieu of pointers because those apparently don't work with vectors
    map<int, int> paths; //given a key n, stores the number of paths from the device to n
};

long countPaths(int, int, vector<device>*);
//int countPathsSub(int, int, int, vector<device>);

int main() {
    ifstream input("servergraph.txt"); //the file to be read
    string current = ""; //the current line of the file
    vector<device> network = {}; //list of every device
    device out; //the output device, which does not appear in the list of devices
    out.name = "out";
    out.outs = {};
    out.paths = {};
    network.push_back(out);
    int svr; //pointer to the device called "svr"
    int dac;
    int fft;

    //read in the file line by line
    while(getline(input, current)) {
        string name = ""; //the name currently being read
        int currentDevice = 0; //index of the active device in the network

        //read the line character by character
        for(int i = 0; i < current.length(); i++) {
            if(current[i] == ':') {
                //a colon terminates the name of the current device
                //cout << "device name: " << name << endl;
                //check to see if the device exists in the network
                bool deviceFound = false; //whether the device has been found
                for(int j = 0; j < network.size(); j++) {
                    //cout << "\"" << network.at(j).name << "\" | \"" << name << "\"" << endl;
                    if(network.at(j).name == name) {
                        //cout << "device " << network.at(j).name << " found" << endl;
                        currentDevice = j;
                        deviceFound = true;
                        name = "";
                        break;
                    }
                }
                if(!deviceFound) {
                    //if the device doesn't exist yet, create it
                    device newDevice;
                    newDevice.name = name;
                    newDevice.outs = {};
                    newDevice.paths = {};
                    name = "";
                    //cout << "device " << network.at(currentDevice).name << " created" << endl;
                    network.push_back(newDevice);
                    currentDevice = network.size() - 1;
                }
            }
            else if(current[i] == ' ') {
                if(name == "") {
                    continue;
                }
                //a space terminates the name of every outgoing connection, except the last one, which is terminated by a line break
                //same deal as above
                //cout << "connecting to device " << name << endl;
                bool deviceFound = false; //whether the device has been found
                for(int j = 0; j < network.size(); j++) {
                    if(network.at(j).name == name) {
                        //cout << "device " << network.at(j).name << " found" << endl;
                        network.at(currentDevice).outs.push_back(j);
                        name = "";
                        deviceFound = true;
                        break;
                    }
                }
                if(!deviceFound) {
                    device newDevice;
                    newDevice.name = name;
                    newDevice.outs = {};
                    newDevice.paths = {};
                    //cout << "device " << newDevice.name << " created" << endl;
                    name = "";
                    network.push_back(newDevice);
                    network.at(currentDevice).outs.push_back(network.size() - 1);
                }
            }
            else {
                name = name + current[i];
            }
        }

        //there will be some characters left at this point
        //do this one more time
        bool deviceFound = false; //whether the device has been found
        //cout << "connecting to device " << name << endl;
        for(int j = 0; j < network.size(); j++) {
            if(network.at(j).name == name) {
                //cout << "device " << network.at(j).name << " found" << endl;
                network.at(currentDevice).outs.push_back(j);
                name = "";
                deviceFound = true;
                break;
            }
        }
        if(!deviceFound) {
            device newDevice;
            newDevice.name = name;
            newDevice.outs = {};
            newDevice.paths = {};
            name = "";
            network.push_back(newDevice);
            //cout << "device " << newDevice.name << " created" << endl;
            network.at(currentDevice).outs.push_back(network.size() - 1);
        }

        if(network.at(currentDevice).name == "svr") {
            svr = currentDevice;
        }
        if(network.at(currentDevice).name == "dac") {
            dac = currentDevice;
        }
        if(network.at(currentDevice).name == "fft") {
            fft = currentDevice;
        }

        //this may look unwieldy, but it will make traversing the network faster
    }

    /*
    //now that the file has been read, let's make sure it has been read correctly
    for(int i = 0; i < network.size(); i++) {
        cout << network.at(i).name << ": ";
        for(int j = 0; j < network.at(i).outs.size(); j++) {
            cout << network.at(network.at(i).outs.at(j)).name << " ";
        }
        cout << network.at(i).outs.size() << endl;
    }
    */

    
    int wp1 = 0; //waypoint 1; the first of dac and fft in the path
    int wp2 = 0;
    long leg2 = countPaths(dac, fft, &network); //number of paths connecting dac and fft
    if(leg2 != 0) {
        wp1 = dac;
        wp2 = fft;
    }
    else {
        wp1 = fft;
        wp2 = dac;
        leg2 = countPaths(fft, dac, &network);
    }
    cout << "found " << leg2 << " paths from " << network.at(wp1).name << " to " << network.at(wp2).name << endl;
    long leg1 = countPaths(svr, wp1, &network);
    cout << "found " << leg1 << " paths from svr to " << network.at(wp2).name << endl;
    long leg3 = countPaths(wp2, 0, &network); //out should always be the first device added to the network
    cout << "found " << leg3 << " paths from " << network.at(wp2).name << " to out" << endl;
    cout << leg1 * leg2 * leg3 << " total relevant paths found" << endl;
    
    //countPaths(svr, dac, network);

    return 0;
}

long countPaths(int start, int end, vector<device>* network) {
    if(network->at(start).paths.count(end) != 0) {
        return network->at(start).paths.at(end);
    }
    int count = 0;
    for(int i = 0; i < network->at(start).outs.size(); i++) {
        if(network->at(network->at(start).outs.at(i)).name == network->at(end).name) {
            count++;
        }
        else {
            count += countPaths(network->at(start).outs.at(i), end, network);
        }
    }
    if(count != 0) {
        cout << "found " << count << " paths from " << network->at(start).name << " to " << network->at(end).name << endl;
    }
    network->at(start).paths.insert({end, count});
    return count;
}
/*
int countPathsSub(int trueStart, int start, int end, vector<device> network) {
    //because APPARENTLY we can't count on the network to be acyclic
    if(start == trueStart) {
        cout << "help" << endl;
        return 0;
    }
    int count = 0;
    for(int i = 0; i < network.at(start).outs.size(); i++) {
        if(network.at(network.at(start).outs.at(i)).name == network.at(end).name) {
            count++;
        }
        else {
            count += countPathsSub(trueStart, network.at(start).outs.at(i), end, network);
        }
    }
    if(count != 0) {
        cout << "found " << count << " paths from " << network.at(start).name << " to " << network.at(end).name << endl;
    }
    return count;
}
*/