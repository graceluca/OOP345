# Quiz Question(s)

﻿# OOP345 Quiz 4 – Version 2

### Before You Start

If Notepad++ is not open, [click here to go to MyApps](https://myapps.senecapolytechnic.ca/?utm_source=chatgpt.com), open Notepad++, and save a file named `quiz4.cpp` on your Desktop.

DO NOT copy and paste your answer into the quiz answer box.

Write and save your answer in `quiz4.cpp`. When you are finished, attach the file to your answer by either:

- Dragging and dropping `quiz4.cpp` from your Desktop into the answer area.
- Clicking the attachment icon and selecting `quiz4.cpp`.
- Do not attach more than one document.

### Instructions

- This is a coding-only quiz worth 10 marks, with a total of 80 rubric points. Each point is worth 10/80 (0.125) marks. Your final mark will be calculated proportionally to the number of points you earn.
- Complete all sections in the same `quiz4.cpp` file.
- Clearly identify each section of your answer using a comment, as shown below:

```
// Section 1
```

- You do not need to reproduce the provided code.
- You may assume all necessary standard library headers are included and `using namespace std;` is present.
- Ensure that your implementation does not cause memory leaks, race conditions or deadlocks.

## Payroll Processing System

A company processes employee payroll records from a file. Each record contains an employee identification number, the number of hours worked and the hourly pay rate.

The company wants to use multiple threads to calculate the total payroll expense and save the result in a report file.

The following structure and class are provided:

```
struct Employee {
   string employeeId{};
   double hoursWorked{};
   float hourlyRate{};
};

class Payroll {
   vector<Employee> m_employees;

public:
   void add(const Employee& employee) {
      m_employees.push_back(employee);
   }

   size_t size() const {
      return m_employees.size();
   }

   const Employee& operator[](size_t index) const {
      return m_employees[index];
   }
};
```

Do not modify the provided structure or class.

## Section 1 – Reading a File (18 points)

Implement the following function:

```
unique_ptr<Payroll> loadPayroll(const string& filename);
```

The function must:

1. Open the specified text file for reading.
2. If the file cannot be opened, throw a `runtime_error` with the message `"Cannot open payroll file"`.
3. Dynamically create a `Payroll` object managed by a smart pointer with exclusive ownership.
4. Read all employee records from the file and add them to the `Payroll` object.
5. Ensure that only successfully read records are added.
6. Return ownership of the dynamically allocated object to the caller.

You may assume that the file contains valid, whitespace-separated data.

Sample file: `employees.txt`

```
E101 35.5 20.00
E102 40.0 25.00
E103 32.0 22.50
E104 37.5 24.00
E105 20.0 18.50
E106 30.0 21.00
```

## Section 2 – Processing a Range of Employees (14 points)

Implement the following function:

```
void calculatePay(const Payroll& payroll,
                  size_t begin, size_t end,
                  double& result);
```

The function must:

1. Calculate the total pay of the employees starting at index `begin`, up to but not including index `end`.
2. Calculate the pay of each employee by multiplying their hours worked by their hourly pay rate.
3. Store the calculated total in `result`, replacing its previous value.
4. If the range is empty, set `result` to zero.

You may assume that the supplied indices are valid.

This function will be executed concurrently by multiple threads. It must not modify the `Payroll` object.

## Section 3 – Multithreaded Processing (20 points)

Implement the following function:

```
double processPayroll(const Payroll& payroll);
```

The function must:

1. Divide the employee records into two approximately equal ranges. If the number of records is odd, the second range will contain one more record than the first.
2. Create and launch two threads, each executing the `calculatePay()` function implemented in Section 2.
3. Assign the first range to the first thread and the second range to the second thread.
4. Have each thread store its calculated pay in a separate local variable belonging to `processPayroll()`.
5. Ensure that both threads complete their tasks before combining their results.
6. Return the combined pay.

Both threads must be launched before waiting for either thread to finish.

Your implementation must also work when the payroll contains zero or one employee record.

## Section 4 – Binary File Operations (16 points)

Implement the following two functions:

```
void saveTotalPay(const string& filename, double totalPay);
```

```
double loadTotalPay(const string& filename);
```

### `saveTotalPay()` (8 points)

The function must:

1. Open the specified file in binary output mode, replacing any existing content.
2. If the file cannot be opened, throw a `runtime_error` with the message `"Cannot open report file"`.
3. Write the binary representation of the total pay to the file without losing its precision.

### `loadTotalPay()` (8 points)

The function must:

1. Open the specified file in binary input mode.
2. If the file cannot be opened, throw a `runtime_error` with the message `"Cannot open report file"`.
3. Read the binary representation of the total pay from the file into a `double` variable.
4. If the total pay cannot be read successfully, throw a `runtime_error` with the message `"Cannot read total pay"`.
5. Return the retrieved total pay.

## Section 5 – Shared Ownership and Client Code (12 points)

Implement the `main()` function that performs the following operations:

1. Call `loadPayroll()` to load the records from `employees.txt`.
2. Receive the returned smart pointer in a variable named `holder` with exclusive ownership.
3. Transfer ownership of the `Payroll` object from `holder` to a smart pointer named `manager` that supports shared ownership.
4. Create another smart pointer named `accountant` that shares ownership of the same object.
5. Release the ownership held by `manager` without destroying the `Payroll` object.
6. Using `accountant`, call `processPayroll()` to calculate the total pay.
7. Save the calculated total pay to `payroll.bin` using `saveTotalPay()`.
8. Retrieve the saved total pay using `loadTotalPay()` and display it on the screen.
9. Catch any `runtime_error` exceptions generated by these operations and display their messages on the standard error stream.

Do not manually deallocate the dynamically allocated object.

Expected output using the sample data:

```
Total payroll: 4330
```

No specific decimal precision or formatting is required.

End of Quiz

# Original Student Answer

Filename: Quiz 4_gcurrier-moritsugu_attempt_2026-12-04-11-49-11_quiz4.cpp

````cpp
// Section 1

unique_ptr<Payroll> loadPayroll(const string& filename) {
	fstream file(filename);
	if (!file_is_open()){
		throw new runtime_error("Cannot open payroll file");
	}
	unique_ptr<Payroll> payroll;
	std::string line = file.read(), id, hours, rate, 
	std::size_t whitespace1, whitespace2;
	while (line == file.read()) {
		whitespace1 = line.find(' ');
		whitespace2 = line.find(' ', whitespace2 + 1);
		if (whitespace1 != std::string::npos && whitespace2 != std::string::npos) {
			id = line.substr(0, whitespace1 - 1);
			hours = line.substr(whitespace1 + 1, whitespace2 - 1);
			rate = line.substr(whitespace2 + 1);
			Employee employee{id, std::stod(hours), std::stod(rate)};
			payroll.add(employee);
		}
	}
	return payroll;
}

// Section 2

void calculatePay(const Payroll& payroll, 
	std::size_t begin, std::size_t end, 
	double& result) {
		result = 0.0;
		if (end <= begin) {
			result += for_each(payroll, begin, end)[const Employee& employee]({
				return employee.hourlyRate * employee.hoursWorked; 
				};
			)	
		}
	}

// Section 3

double processPayroll(const Payroll& payroll) {
	std::size_t begin1, end1, begin2, end2;
	double result1, result2;
	if (payroll.size() == 0) {
		return 0.0;
	}
	else if (payroll.size() == 1) {
		calculatePay(payroll, 0, 1, result1);
		return result1;
	}
	begin1 = 0;
	end1 = payroll.size() / 2;
	begin2 = (payroll.size() / 2) + 1;
	end2 = payroll.size();
	thread_local t1, t2;
	t1(calculatePay(payroll, begin1, end1, result1&));
	t2(calculatePay(payroll, begin2, end2, result2&));
	return result1 + result2;
}

// Section 4

void saveTotalPay(const string& filename, double totalPay) {
	fstream[b1] file(filename);
	if (!file_is_open()) {
		throw new runtime_error("Cannot open report file");
	}
	file.erase();
	file.write(totalPay);
}

double loadTotalPay(const string& filename) {
	fstream[b1] file(filename);
	if (!file_is_open()) {
		throw new runtime_error("Cannot open report file");
	}
	double totalPay; 
	std::string line = file.read();
	if (std::stod(line)) {
		totalPay = std::stod(line);
	}
	else {
		throw new runtime_error("Cannot read total pay");
	}
	return totalPay;
}

// Section 5

int main() {
	try {
		unique_ptr<Payroll> holder = loadPayroll("employees.txt");
		shared_ptr<Payroll> manager = holder;
		auto accountant = &manager;
		manager = nullptr;
		double totalPay = processPayroll(accountant);
		saveTotalPay("payroll.bin", totalPay);
		double loadedPay = loadTotalPay("payroll.bin");
		std::cout << "Total payroll: " << loadedPay;
	}
	catch (runtime_error error) {
		std::cerr << error;
	}
	return 0;
}
````

# Feedback

# Quiz 4

Student: Grace Currier-Moritsugu
Seneca User ID: gcurrier-moritsugu
Assessment Version: Version 2
Points: **55**/80
Final Mark: **6.88**/10

## Marking

### Section 1 - Reading a File

* 3/3 Signature - unique_ptr<Payroll>: 1, loadPayroll: 1, const string& parameter: 1
* 1.5/2 Opening file - ifstream: 1, filename: 1
  - Use ifstream, or open fstream explicitly for input only. The default fstream mode also requires writing.
* 2/3 Error handling - stream state check: 1, throw runtime_error: 1, correct message: 1
  - Throw runtime_error by value. throw new runtime_error throws a pointer instead.
* 1/3 Exclusive ownership - unique_ptr<Payroll>: 1, dynamic allocation: 1, correct initialization: 1
  - The unique_ptr is declared but no Payroll object is allocated or attached to it.
* 1/1 Declaring an Employee object
* 2/4 Reading records - loop controlled by successful extraction: 1, employeeId: 1, hoursWorked: 1, hourlyRate: 1
  - Read each line successfully before processing it. file.read() is not a line-reading function, and the substring boundaries and second-space search are incorrect.
* 1/1 Adding the successfully read record
* 1/1 Returning ownership to the caller

### Section 2 - Processing a Range of Employees

* 5/5 Signature - void: 1, function name: 1, const Payroll&: 1, both size_t parameters: 1, double&: 1
* 2/2 Initialization - modifying result: 1, setting it to zero: 1
* 2/4 Iteration - loop: 1, starting at begin: 1, stopping before end: 1, increment: 1
  - The for_each expression is not a working iteration over the supplied range. The end <= begin condition also prevents processing nonempty valid ranges.
* 3/3 Pay calculation - hoursWorked: 1, multiplication by hourlyRate: 1, accumulating into result: 1

### Section 3 - Multithreaded Processing

* 3/3 Signature - double: 1, function name: 1, const Payroll&: 1
* 2/2 Range division - obtaining payroll size: 1, dividing by two: 1
* 2/2 Separate result variables - result1: 1, result2: 1
* 2.5/5 First thread - thread creation: 1, correct function: 1, passing payroll by reference: 1, correct range: 1, passing result1 by reference: 1
  - thread_local is a storage specifier, not a thread type. Construct a thread with the function and arguments, using cref(payroll) and ref(result1).
* 1.5/5 Second thread - thread creation: 1, correct function: 1, passing payroll by reference: 1, correct range: 1, passing result2 by reference: 1
  - The second range must begin at size()/2, without adding one. Construct a thread with the callable and reference-wrapped arguments.
* 0/2 Synchronization - joining each thread after both threads have been launched: 1 each
  - Join both threads before combining their results.
* 1/1 Returning the combined result after both threads have completed

### Section 4.1 - Saving Total Pay

* 2/2 Signature - void and correct function name: 1, correct parameters: 1
* 1/2 Opening file - ofstream with filename: 1, binary output mode with replacement of existing content: 1
  - Open an output stream with binary and truncation modes. The [b1] syntax does not select binary mode.
* 1.5/2 Error handling - checking stream state: 1, throwing correct exception with message: 1
  - Throw runtime_error by value, rather than allocating an exception pointer.
* 0/2 Binary writing - write with correctly cast address: 1, correct number of bytes: 1
  - write needs the address of totalPay cast to const char* and sizeof(totalPay).

### Section 4.2 - Loading Total Pay

* 2/2 Signature - double and correct function name: 1, const string& parameter: 1
* 1/2 Opening file - ifstream with filename: 1, binary input mode: 1
  - Open an input stream with ios::binary.
* 0.5/1 Correct file-opening error handling
  - Throw runtime_error by value, rather than an exception pointer.
* 0/1 Binary reading - reading the correct number of bytes into totalPay using a correctly cast address
  - Read sizeof(double) bytes into the address of totalPay. Converting a text line is not binary input.
* 0.5/1 Correct error handling for unsuccessful reading
  - Check the read operation, rather than whether a converted number is nonzero. Zero is a valid total pay. Throw the exception by value.
* 1/1 Returning the retrieved total pay

### Section 5 - Shared Ownership and Client Code

* 1/1 Correct main signature
* 1/1 Correct placement of operations inside try block
* 2/2 Loading payroll - correct function call and filename: 1, receiving exclusive ownership: 1
* 1/2 Ownership transfer - shared_ptr<Payroll>: 1, transferring exclusive ownership using move: 1
  - Move holder into the shared_ptr; a unique_ptr cannot be copied.
* 0/1 Sharing ownership with accountant
  - A pointer to manager does not share ownership. Create another shared_ptr from manager.
* 1/1 Releasing manager's ownership without destroying the object
* 0.5/1 Processing payroll by dereferencing accountant
  - Dereference the shared owner when passing the Payroll to processPayroll.
* 1/1 Saving the calculated total pay to the correct file
* 1/1 Retrieving and displaying the saved total pay
* 0.5/1 Catching runtime_error and displaying its message on cerr
  - Display error.what() on cerr. The exception object itself has no stream insertion operator.

Points: **55**/80
Final Mark: **6.88**/10

## Feedback

Grace Currier-Moritsugu, You identify the main functions and show the intended pay calculation and client sequence. Several parts still use operations that these C++ types do not provide. Practise allocating an object for unique_ptr, reading records, constructing and joining threads, binary read and write calls, and transferring ownership with move.

# Rubric

````cpp
//# 10

#include <iostream>
#include <fstream>
#include <memory>
#include <vector>
#include <string>
#include <thread>
#include <functional>
#include <stdexcept>
#include <utility>

using namespace std;

// Employee structure and Payroll class
// are assumed to be provided.


//+ Section 1 - Reading a File
unique_ptr<Payroll> loadPayroll(const string& filename) {
   //- 3 Signature - unique_ptr<Payroll>: 1, loadPayroll: 1, const string& parameter: 1

      //+
   ifstream file(filename);
   //- 2 Opening file - ifstream: 1, filename: 1

   //+
   if (!file)
      throw runtime_error("Cannot open payroll file");
   //- 3 Error handling - stream state check: 1, throw runtime_error: 1, correct message: 1

   //+
   unique_ptr<Payroll> payroll(new Payroll);
   //- 3 Exclusive ownership - unique_ptr<Payroll>: 1, dynamic allocation: 1, correct initialization: 1

   //+
   Employee employee;
   //- 1 Declaring an Employee object

   //+
   while (file >> employee.employeeId >> employee.hoursWorked >> employee.hourlyRate) {
      //- 4 Reading records - loop controlled by successful extraction: 1, employeeId: 1, hoursWorked: 1, hourlyRate: 1

         //+
      payroll->add(employee);
      //- 1 Adding the successfully read record
   }

   //+
   return payroll;
   //- 1 Returning ownership to the caller
}


//+ Section 2 - Processing a Range of Employees
void calculatePay(const Payroll& payroll,
   size_t begin, size_t end,
   double& result) {
   //- 5 Signature - void: 1, function name: 1, const Payroll&: 1, both size_t parameters: 1, double&: 1

      //+
   result = 0.0;
   //- 2 Initialization - modifying result: 1, setting it to zero: 1

   //+
   for (size_t i = begin; i < end; i++) {
      //- 4 Iteration - loop: 1, starting at begin: 1, stopping before end: 1, increment: 1

         //+
      result += payroll[i].hoursWorked * payroll[i].hourlyRate;
      //- 3 Pay calculation - hoursWorked: 1, multiplication by hourlyRate: 1, accumulating into result: 1
   }
}


//+ Section 3 - Multithreaded Processing
double processPayroll(const Payroll& payroll) {
   //- 3 Signature - double: 1, function name: 1, const Payroll&: 1

      //+
   size_t mid = payroll.size() / 2;
   //- 2 Range division - obtaining payroll size: 1, dividing by two: 1

   //+
   double result1{}, result2{};
   //- 2 Separate result variables - result1: 1, result2: 1

   //+
   thread t1(calculatePay, cref(payroll),
      0, mid, ref(result1));
   //- 5 First thread - thread creation: 1, correct function: 1, passing payroll by reference: 1, correct range: 1, passing result1 by reference: 1

   //+
   thread t2(calculatePay, cref(payroll),
      mid, payroll.size(), ref(result2));
   //- 5 Second thread - thread creation: 1, correct function: 1, passing payroll by reference: 1, correct range: 1, passing result2 by reference: 1

   //+
   t1.join();
   t2.join();
   //- 2 Synchronization - joining each thread after both threads have been launched: 1 each

   //+
   return result1 + result2;
   //- 1 Returning the combined result after both threads have completed
}


//+ Section 4.1 - Saving Total Pay
void saveTotalPay(const string& filename, double totalPay) {
   //- 2 Signature - void and correct function name: 1, correct parameters: 1

      //+
   ofstream file(filename, ios::binary);
   //- 2 Opening file - ofstream with filename: 1, binary output mode with replacement of existing content: 1

   //+
   if (!file)
      throw runtime_error("Cannot open report file");
   //- 2 Error handling - checking stream state: 1, throwing correct exception with message: 1

   //+
   file.write(reinterpret_cast<const char*>(&totalPay),
      sizeof(totalPay));
   //- 2 Binary writing - write with correctly cast address: 1, correct number of bytes: 1
}


//+ Section 4.2 - Loading Total Pay
double loadTotalPay(const string& filename) {
   //- 2 Signature - double and correct function name: 1, const string& parameter: 1

      //+
   ifstream file(filename, ios::binary);
   //- 2 Opening file - ifstream with filename: 1, binary input mode: 1

   //+
   if (!file)
      throw runtime_error("Cannot open report file");
   //- 1 Correct file-opening error handling

   double totalPay{};

   //+
   file.read(reinterpret_cast<char*>(&totalPay),
      sizeof(totalPay));
   //- 1 Binary reading - reading the correct number of bytes into totalPay using a correctly cast address

   //+
   if (!file)
      throw runtime_error("Cannot read total pay");
   //- 1 Correct error handling for unsuccessful reading

   //+
   return totalPay;
   //- 1 Returning the retrieved total pay
}


//+ Section 5 - Shared Ownership and Client Code
int main() {
   //- 1 Correct main signature

      //+
   try {
      //- 1 Correct placement of operations inside try block

         //+
      unique_ptr<Payroll> holder = loadPayroll("employees.txt");
      //- 2 Loading payroll - correct function call and filename: 1, receiving exclusive ownership: 1

      //+
      shared_ptr<Payroll> manager = move(holder);
      //- 2 Ownership transfer - shared_ptr<Payroll>: 1, transferring exclusive ownership using move: 1

      //+
      shared_ptr<Payroll> accountant = manager;
      //- 1 Sharing ownership with accountant

      //+
      manager.reset();
      //- 1 Releasing manager's ownership without destroying the object

      //+
      double totalPay = processPayroll(*accountant);
      //- 1 Processing payroll by dereferencing accountant

      //+
      saveTotalPay("payroll.bin", totalPay);
      //- 1 Saving the calculated total pay to the correct file

      //+
      cout << "Total payroll: " << loadTotalPay("payroll.bin") << endl;
      //- 1 Retrieving and displaying the saved total pay

   }

   //+
   catch (const runtime_error& err) {
      cerr << err.what() << endl;
   }
   //- 1 Catching runtime_error and displaying its message on cerr

   return 0;
}
````
