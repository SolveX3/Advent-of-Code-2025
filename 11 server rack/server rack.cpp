#include <iostream>
#include <fstream>
#include <string>

using namespace std;

struct device {
    string name;
    vector<int> outs; //in lieu of pointers because those apparently don't work with vectors
};

int countPaths(int, vector<device>);

int main() {
    ifstream input("servergraph.txt"); //the file to be read
    string current = ""; //the current line of the file
    vector<device> network = {}; //list of every device
    device out; //the output device, which does not appear in the list of devices
    out.name = "out";
    out.outs = {};
    network.push_back(out);
    int you; //pointer to the device called "you"

    //read in the file line by line
    while(getline(input, current)) {
        string name = ""; //the name currently being read
        int currentDevice = 0; //index of the active device in the network

        //read the line character by character
        for(int i = 0; i < current.length(); i++) {
            if(current[i] == ':') {
                //a colon terminates the name of the current device
                cout << "device name: " << name << endl;
                //check to see if the device exists in the network
                bool deviceFound = false; //whether the device has been found
                for(int j = 0; j < network.size(); j++) {
                    //cout << "\"" << network.at(j).name << "\" | \"" << name << "\"" << endl;
                    if(network.at(j).name == name) {
                        cout << "device " << network.at(j).name << " found" << endl;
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
                    name = "";
                    cout << "device " << network.at(currentDevice).name << " created" << endl;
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
                cout << "connecting to device " << name << endl;
                bool deviceFound = false; //whether the device has been found
                for(int j = 0; j < network.size(); j++) {
                    if(network.at(j).name == name) {
                        cout << "device " << network.at(j).name << " found" << endl;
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
                    cout << "device " << newDevice.name << " created" << endl;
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
        cout << "connecting to device " << name << endl;
        for(int j = 0; j < network.size(); j++) {
            if(network.at(j).name == name) {
                cout << "device " << network.at(j).name << " found" << endl;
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
            name = "";
            network.push_back(newDevice);
            cout << "device " << newDevice.name << " created" << endl;
            network.at(currentDevice).outs.push_back(network.size() - 1);
        }

        if(network.at(currentDevice).name == "you") {
            you = currentDevice;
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

    countPaths(you, network);

    return 0;
}

int countPaths(int index, vector<device> network) {
    int count = 0;
    for(int i = 0; i < network.at(index).outs.size(); i++) {
        if(network.at(network.at(index).outs.at(i)).name == "out") {
            count++;
        }
        else {
            count += countPaths(network.at(index).outs.at(i), network);
        }
    }
    cout << "found " << count << " paths from " << network.at(index).name << endl;
    return count;
}