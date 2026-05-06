// Library Management System

/*1. Resource Management
Create a hierarchy for library resources:
Base Class: LibraryResource
 Attributes: resourceID (int), title (string), author (string), isAvailable (bool).
 Methods:
o Constructor to initialize all attributes
o Getters and setters for all attributes
o displayDetails() - displays resource details
o calculateLateFee(int daysLate) - returns late fee

Derived Classes:
Class Inherits From Additional Attributes calculateLateFee() Implementation

Book LibraryResource

ISBN (string), pageCount (int
) Fee = daysLate * 5 (Rs.)

Magazine
LibraryResource 
issueNumber (int) Fee = daysLate * 3 (Rs.)

DVD LibraryResource duration (int, in minutes) Fee = daysLate * 10 (Rs.)

2. Member Management with Composition
Create a class LibraryMember to manage users. The LibraryMember class must have
a composition relationship with LibraryResource. This means when a member is removed, their
borrowing record is also removed.

Attributes:
 memberID (int)
 name (string)
 borrowedItems (an array or vector of LibraryResource objects by value - NOT pointers, since
polymorphism is excluded)

Methods:
 Constructor to initialize memberID and name
 borrowResource(LibraryResource res) - Marks the resource as unavailable and adds it to the
member&#39;s list
 returnResource(int resourceID) - Marks the resource as available and removes it from the list
 displayBorrowedItems() - Displays details of all borrowed items (calls the
object&#39;s displayDetails() directly)
 calculateTotalLateFee(int daysLate) - Calculates total late fee for all borrowed items (calls
each resource&#39;s calculateLateFee())

Composition Implementation:
 The borrowedItems vector stores LibraryResource objects by value (not pointers)
 When a LibraryMember object is destroyed, all borrowed items are automatically destroyed

3. Administrative Access with Friend Function
Implement a friend function that allows administrative access to the system. This function should be able
to view all resources in the library (including their availability status) and view details of any member,
regardless of the private access specifiers.
Friend Function Signature:
What the admin view should display:
 All resources in the library with their availability status
 All registered members with their borrowed items

4. this Pointer Usage
You must explicitly use the this pointer in at least two different places in your code. Suggested locations:
1. In a setter function to distinguish between parameter and member variable:
2. In a function that returns the current object for method chaining:

Document each usage of the this pointer with a comment explaining why it is used.

5. Menu-Driven Interface
Implement a console-based menu-driven interface that allows the user to perform the following
operations:
# Operation Description
1 Add a new Resource Add Book, Magazine, or DVD to library
2 Register a new Member Add a new library member
3 Borrow a Resource By Member ID and Resource ID
4 Return a Resource By Member ID and Resource ID
5 Display all Resources Show all resources with availability
6 Display Member&#39;s borrowed
items Show what a specific member has borrowed
7 Calculate Late Fee Takes Member ID and days late, displays total fee for all

borrowed items

8 Admin View Invoke the friend function to view all data
9 Exit Exit the program
Note: Since exception handling is excluded, you should use simple if-else statements to check for invalid
operations and display appropriate error messages (e.g., &quot;Resource already borrowed&quot;, &quot;Member not
found&quot;).

OOP Concepts to Demonstrate
Your code must explicitly demonstrate the following concepts:
Concept Implementation Requirement
Inheritance Book, Magazine, and DVD must inherit from LibraryResource using public inheritance
Function
Hiding

Each derived class implements its own calculateLateFee() that hides the base class
version
Compositio
n

LibraryMember contains borrowedItems vector that stores LibraryResource objects by
value (strong ownership)

Friend
Function

adminView() function declared as friend of both Library class
and LibraryMember class

this Pointer Used explicitly in at least two different places with comments explaining why
*/

#include <iostream>
using namespace std;

class Library;  // declaration - for friend function

class LibraryResource
{
	int resourceID;
	string title;
	string author;
	bool isAvailable;

public:
	LibraryResource(int id, string t, string a, bool av)
	{
		resourceID = id;
		title = t;
		author = a;
		isAvailable = av;
	}

	void setResourceID(int id)
	{
		this->resourceID = id; // this pointer - to distinguish between parameter and member variable
		// this pointer assigns the value of the parameter to the variable - resourceID
	}

	void setTtile(string t)  // setters
	{
		this->title = t;
	}

	void setAuthor(string a)
	{
		this->author = a;
	}

	void setIsAvailable(bool status)
	{
		this->isAvailable = status;
	}

	int getResourceID()  // getters
	{
		return resourceID;
	}

	string getTitle()
	{
		return title;
	}

	string getAuthor()
	{
		return author;
	}

	bool getIsAvailable()
	{
		return isAvailable;
	}

	void displayDetails()
	{
		cout << "Resource ID: " << resourceID << endl;
		cout << "Title: " << title << endl;
		cout << "Author: " << author << endl;

		if (isAvailable == true)
		{
			cout << "Status: Available" << endl;
		}

		else
		{
			cout << "Status: Unavailable" << endl;
		}

	}

	double calculateLateFee(int daysLate)
	{
		return 0.0; // base class returns 0
		// derived class (LibraryMember) overrides this function - to calculate late fee
	}

	friend void adminView(Library& l); // friend function for admin to access resource details

};

// LibraryMember - composition
// uses array(not vector) of LibraryResource obj

class LibraryMember
{
	int memberID;
	string name;
	LibraryResource borrowedItems[6]; // composition here 
	int borrowedCount;

public:

	LibraryMember(int id, string n) // constructor
	{
		memberID = id;
		name = n;
		borrowedCount = 0; 
	}

	int getMemberID()  // getters
	{
		return memberID;
	}

	string getName()
	{
		return name;
	}

	void borrowResource(LibraryResource& res)
	{

		if (borrowedCount < 6)
		{
			if (!res.getIsAvailable())
			{
				cout << "Resource already borrowed." << endl;
				return;
			}

			borrowedItems[borrowedCount] = res; // adding a resource to the member's borrowing list 
			borrowedCount++;
			res.setIsAvailable(false);
		}
		else
		{
			cout << "Cannot borrow more than 6 items." << endl;
		}
	}

	void returnResource(int resourceID)
	{
		for (int i = 0; i < borrowedCount; i++) // searching for the book ID
		{
			if ((borrowedItems[i].getResourceID()) == resourceID)
			{
				borrowedItems[i].setIsAvailable(true); // marking available (found)

				for (int j = i; j < borrowedCount - 1; j++) // sinne found - removing from the member's borrowed list
				{
					borrowedItems[j] = borrowedItems[j + 1];
				}
				borrowedCount--;
				return;
			}
			
		}
		cout << "Resource not found in borrowed items." << endl; // if not found
	}

	void displayBorrowedItems()
	{
		for (int i = 0; i < borrowedCount; i++)
		{
			borrowedItems[i].displayDetails();  // displayDetails() used - composition
			cout << endl;
		}
	}

	double calculateTotalLateFee(int daysLate)
	{
		double totalFee = 0.0;
		for (int i = 0; i < borrowedCount; i++)
		{
			totalFee = totalFee + borrowedItems[i].calculateLateFee(daysLate); // calculateLateFee() used - composition
		}
		return totalFee;
	}
};

class Library
{
	LibraryResource resources[20]; // resources array 
	LibraryMember members[10]; // members array

	int resourceCount;
	int memberCount;

public:
	Library()  // constructor
	{
		resourceCount = 0;
		memberCount = 0;
	}

	void addResource(LibraryResource r)  // adding a book
	{
		if (resourceCount < 20)
		{
			resources[resourceCount] = r; // adding book if space
			resourceCount++;
		}

		else
		{
			cout << "No more space to add resources." << endl;
		}
	}

	void addMember(LibraryMember m)  // adding a member
	{
		if (memberCount < 10)
		{
			members[memberCount] = m; // adding member if space
			memberCount++;
		}
		else
		{
			cout << "No more space to add members." << endl;
		}
	}

	LibraryResource* findResource(int id)  // finding a book
	{
		for (int i = 0; i < resourceCount; i++)
		{
			if ((resources[i].getResourceID()) == id)
			{
				return &resources[i]; // returning address of the book if found
			}
		}
		return nullptr; // if not found
	}

	LibraryMember* findMember(int id)  // finding a member
	{
		for (int i = 0; i < memberCount; i++)
		{
			if ((members[i].getMemberID()) == id)
			{
				return &members[i]; // returning address of the member if found
			}
		}
		return nullptr; // if not found
	}

	void displayAllResources()
	{
		for (int i = 0; i < resourceCount; i++)
		{
			resources[i].displayDetails();
			cout << endl;
		}
	}

	friend void adminView(Library& l); // friend function for admin to access member details
};

void adminView(Library& l)  // friend function to display all info
{
	cout << "----Admin View----" << endl;
	
	cout << "--Library Resources--" << endl;
	for (int i = 0; i < l.resourceCount; i++)
	{
		l.resources[i].displayDetails();
		cout << endl;
	}

	cout << "--Library Members--" << endl;
	for (int j = 0; j < l.memberCount; j++)
	{
		cout << "Member ID: " << l.members[j].getMemberID() << endl;
		cout << "Name: " << l.members[j].getName() << endl;
		cout << "Borrowed Items: " << endl;
		l.members[j].displayBorrowedItems(); // displayBorrowedItems() used - friend function
		cout << endl;
	}
}

int main()
{
	Library lib;

	int choice;
	do
	{
		cout << "------------------- Library Management System-------------------" << endl;

		cout << "1. Add a new Resource" << endl;   //addResource
		cout << "2. Register a new Member" << endl;  //addMember
		cout << "3. Borrow a Resource" << endl;  //borrowResource
		cout << "4. Return a Resource" << endl;  //returnResource
		cout << "5. Display all Resources" << endl;  
		cout << "6. Display Member's borrowed items" << endl;  //displayBorrowedItems
		cout << "7. Calculate Late Fee" << endl;  //calculateTotalLateFee
		cout << "8. Admin View" << endl;  //adminView
		cout << "9. Exit" << endl;

		cout << "Enter your choice: ";
		cin >> choice;

		if (choice == 1)  // adding resource
		{
			int id;
			string title, author;
			bool avail = true;

			cout << "Enter Resource Id: ";
			cin >> id;

			cout << "Enter Tile: ";
			cin >> title;

			cout << "Enter Author: ";
			cin >> author;

			LibraryResource r(id, title, author, avail);
			lib.addResource(r);

			cout << "Resource added successfully." << endl;
		}

		else if (choice == 2)  // ading mem
		{
			int id;
			string name;

			cout << "Enter Member ID: ";
			cin >> id;

			cout << "Enter Member name: ";
			cin >> name;

			LibraryMember m(id, name);
			lib.addMember(m);

			cout << "Member added successfully." << endl;
		}

		else if (choice == 3)  // borrwing resource
		{
			int memberID;
			int resourceID;

			cout << "Enter Member ID: ";
			cin >> memberID;

			cout << "Enter Resource ID: ";
			cin >> resourceID;

			LibraryMember* m = lib.findMember(memberID);
			LibraryResource* r = lib.findResource(resourceID);

			if (m != nullptr && r != nullptr)
			{
				if (r->getIsAvailable() == false)
				{
					cout << "Resource already borrowed." << endl;
				
				}
				else
				{
					m->borrowResource(*r); // borrowResource() used - composition
					cout << "Resource borrowed successfully." << endl;
				}
			}

			else
			{
				cout << "Member or Resource not found." << endl;
			}
		}

		else if (choice == 4)  // returning resource
		{
			int memberID;
			int resourceID;

			cout << "Enter Member ID: ";
			cin >> memberID;

			cout << "Enter Resource ID: ";
			cin >> resourceID;

			LibraryMember* m = lib.findMember(memberID);
			LibraryResource* r = lib.findResource(resourceID);

			if (m != nullptr && r != nullptr)  // in case resource is found
			{
				m->returnResource(resourceID); // returnResource() used - composition
				r->setIsAvailable(true); 
				cout << "Resource returned successfully." << endl;
			}
			else
			{
				cout << "Member not found." << endl;
			}
		}

		else if (choice == 5)  // displaying all resources
		{
			cout << "-- Library Resources --" << endl;
			lib.displayAllResources();
			cout << endl;
			
		}

		else if (choice == 6)  // displaying borrowed items
		{
			int memberID;

			cout << "Enter Member ID: ";
			cin >> memberID;

			LibraryMember* m = lib.findMember(memberID);
			if (m != nullptr)
			{
				m->displayBorrowedItems(); // displayBorrowedItems() used - friend function
			}
			else
			{
				cout << "Member not found." << endl;
			}
		}

		else if (choice == 7)  // calculating late fee
		{
			int memberID;
			int daysLate;

			cout << "Enter Member ID: ";
			cin >> memberID;

			cout << "Enter days late: ";
			cin >> daysLate;

			cout << endl;

			LibraryMember* m = lib.findMember(memberID);

			if (m != nullptr)
			{
				double fee = m->calculateTotalLateFee(daysLate); // calculateTotalLateFee() used - composition
				cout << "Total Late Fee: Rs. " << fee << endl;
			}
			else
			{
				cout << "Member not found." << endl;
			}
		}

		else if (choice == 8)  //admin view
		{
			adminView(lib); // adminView() used - friend function
		}

		else if (choice == 9)  // exit
		{
			cout << "Exiting Library System." << endl;
		}

		else
		{
			cout << "Invalid choice. Please try again." << endl;
		}


	} while (choice != 9);
	return 0;
}