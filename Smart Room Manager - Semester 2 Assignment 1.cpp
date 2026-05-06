// Assignment: Smart room manager - program that manages smart room devices - each device is object and room is class

// Part 1: device class
// device class: data members: name, bool isOn, int brightness
// functions: default constructor, overloaded constructor, destructor
		// setters: setName, setBrightness (validate brightness 0-100)
		// getters: getName const, getBrightness const, getstatus const turnOn, turnOff
		// display: void showinfo const


#include <iostream>
#include <cstring>
using namespace std;

class Device
{
	string name;  // private data members
	bool isOn;
	int brightness;

public:
	Device()  // default constructor
	{
		name = "Unknown";
		isOn = false;
		brightness = 50;
	}

	Device(string n, bool on, int b)  // overloaded constructor
	{
		name = n;
		isOn = on;
		setBrightness(b);  // checks the brightness range before setting it
	}z

	~Device()  // destructor
	{
		cout << "Device [" << name << "] removed." << endl;
	}

	void setName(string n)
	{
		name = n;
	}

	void setBrightness(int b)  // setter setting value of brightness after checking it
	{
		if (b >= 0 && b <= 100)
		{
			brightness = b;
		}
		else
		{
			cout << "Brightness must be between 0 and 100." << endl;
		}
	}

	string getName() const  // getter
	{
		return name;
	}

	int getBrightness() const  // getter
	{
		return brightness;
	}

	void turnOn()  // to turn on the device
	{
		isOn = true;
	}

	void turnOff()
	{
		isOn = false;
	}

	bool getstatus() const  // getter to return status of device
	{
		return isOn;
	}

	void showInfo() const
	{
		cout << "Device name: " << name << endl;

		if (isOn)  // for status of device
		{
			cout << "Status: ON" << endl;
		}
		else
		{
			cout << "Status: OFF" << endl;
		}
		cout << "Brightness: " << brightness << endl;
	}
};

// Part 2: room class
// room class: data members: roomName, Device devices[5], int count
// functions: constructor Room, destructor
		// addDevice - add device to array is space available
		// showAllDevices const - show all devices in room 
		// findDevice - returns index of device in array, -1 if not found
		// void toggleDevice - turns on/off
		// void setDeviceBrightness - sets brightness of device
// show menu repeatedly until user chooses to exit

class Room
{
	string roomName;
	Device devices[5];  // array of 5 devices - composition (as class Device is used)
	int count;  // number of devices currently in the room

public:
	Room(string r)  // constructor
	{
		roomName = r;
		count = 0;
		cout << "Room" << roomName << " created." << endl;
	}

	~Room()  // detructor
	{
		cout << "Room [" << roomName << "] manager closed." << endl;
	}

	void addDevice(Device d)   // function to add device in the array
	{
		if (count < 5)
		{
			devices[count] = d;
			count++;
			cout << "Device added to the room " << endl;
		}
		else
		{
			cout << "No space available." << endl;
		}
	}

	void showAllDevices() const
	{
		if (count == 0)
		{
			cout << "No devices in the room yet." << endl;
			return;
		}
		cout << "Devices in the room [" << roomName << "]:" << endl;
		for (int i = 0; i < count; i++)
		{
			devices[i].showInfo();  // using function of class Device - composition
			cout << endl;
		}
	}

	int findDevice(string name)
	{
		for (int i = 0; i < count; i++)
		{
			if ((devices[i].getName()) == name)
			{
				return i;  // returns index of the device if found
			}
		}
		return -1;  // returns -1 elsewise as loop ends

	}

	void toggleDevice(string name)
	{
		int index = findDevice(name);  // check whether the device to turn on/off is avaiable or not
		if (index != -1)
		{
			if (devices[index].getstatus())
			{
				devices[index].turnOff();
				cout << "Device turned off." << endl;
			}
			else
			{
				devices[index].turnOn();
				cout << "Device turned on. " << endl;
			}
		}
		else
		{
			cout << "Could not find device. Device not available." << endl;
		}
	}

	void setDeviceBrightness(string name, int brightness)
	{
		int index = findDevice(name);  // check whether the device to set brightness is avaiable or not
		if (index != -1)
		{
			devices[index].setBrightness(brightness);
			cout << "Brightness set." << endl;
		}
		else
		{
			cout << "Could not find device. Device not available." << endl;
		}
	}
};

// creating main function code and showing menu repeatedly until user chooses to exit

int main()
{
	Room bedRoom("Bedroom");  // creating object of class Room
	int choice;
	string deviceName;

	do
	{
		cout << endl;
		cout << " --- Menu --- " << endl;
		cout << "1. Add a device" << endl;
		cout << "2. Show all devices" << endl;
		cout << "3. Turn device ON/OFF" << endl;
		cout << "4. Change brightness" << endl;
		cout << "5. Exit" << endl;

		cout << endl;

		cout << "Enter your choice: ";
		cin >> choice;
		cout << endl;

		switch (choice)
		{
		case 1:  // add device
			cout << "Enter the device name: ";
			cin >> deviceName;
			bedRoom.addDevice(Device(deviceName, false, 50));  // adding device - use of default constructor to set values
			break;

		case 2:  // show all devices
			bedRoom.showAllDevices();
			break;

		case 3:  // turn device on/off - toggleDevice
			cout << "Enter the device name: ";
			cin >> deviceName;
			bedRoom.toggleDevice(deviceName);
			break;

		case 4:  // chamge brightness
			cout << "Enter the device name: ";
			cin >> deviceName;
			cout << endl;

			int brightness;
			cout << "Enter the brightness: ";
			cin >> brightness;
			bedRoom.setDeviceBrightness(deviceName, brightness);
			break;

		case 5:  // exit
			cout << "Program exiting..." << endl;
			break;

		default:
			cout << "Choice invalid. Please try again." << endl;
		}

	} while (choice != 5);
	return 0;
}