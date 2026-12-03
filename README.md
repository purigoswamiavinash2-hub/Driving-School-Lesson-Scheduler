# Driving-School-Lesson-Scheduler
A C++ based Driving School Lesson Scheduler using OOP, function overloading, arrays, and clash detection.
# P269 - Driving School Lesson Scheduler

## 📌 Project Overview

**Project Title:** Driving School Lesson Scheduler  
**Project ID:** P269  
**Project Domain:** Automobile Services  
**Difficulty Level:** Medium  
**Estimated Completion Time:** 5–6 Hours  

This project is a console-based C++ application for scheduling driving lessons. It uses arrays of objects, function overloading, structures, and exception handling to manage instructors, learners, and lesson schedules.

## 🎯 Project Objective

Use arrays of objects and overloaded functions for efficient driving lesson scheduling.

## 📝 Problem Statement

The system is designed to schedule driving lessons.

- Instructors are stored in an array of objects.
- Overloaded `schedule()` functions provide different ways to schedule a lesson.
- A lesson can be scheduled by learner and slot.
- A lesson can be scheduled by learner and preferred instructor.
- A lesson can also be scheduled by learner only, using the first available instructor.
- Lesson details are stored using a structure.
- Scheduling clashes raise exceptions.
- The system displays a weekly timetable.

## ⚙️ Key Functional Requirements

1. Store instructors and learners in arrays.
2. Overload `schedule()` in three ways.
3. Describe lessons using a structure.
4. Throw exceptions for scheduling clashes.
5. Print the weekly timetable.

## 🧠 Primary OOP Concepts

- Array of Objects
- Function Overloading

## 🔧 Supporting OOP Concepts

- Classes and Objects
- Constructors
- Structures
- Exception Handling

## 🏗️ Classes and Structure

The project contains the following main components:

### `Lesson`
A structure used to store lesson details such as learner, instructor, day, and slot.

### `Instructor`
Manages instructor information and availability.

### `Learner`
Stores learner information.

### `DrivingSchool`
Manages learners, instructors, lesson scheduling, clash detection, and the weekly timetable.

## 📅 Scheduling Methods

The `schedule()` function is overloaded in three ways:

### 1. By Learner and Slot

```cpp
schedule(int l, int d, int s);
```

Schedules a lesson for a learner on a specific day and time slot.

### 2. By Learner and Preferred Instructor

```cpp
schedule(int l, string insName);
```

Schedules a lesson with the learner's preferred instructor.

### 3. By Learner Only

```cpp
schedule(int l);
```

Automatically finds the first available instructor and time slot.

## 👨‍🏫 Instructors

The system contains three instructors:

- Sharma
- Verma
- Khan

## 📆 Working Days

- Monday
- Tuesday
- Wednesday
- Thursday
- Friday
- Saturday

## ⏰ Available Time Slots

- 9:00–10:00
- 10:00–11:00
- 2:00–3:00
- 3:00–4:00

## 🚫 Clash Handling

The program checks for scheduling conflicts.

Examples:

- A learner cannot have two lessons at the same time.
- An instructor cannot be assigned to two lessons in the same slot.
- Invalid learner, day, or slot values generate exceptions.
- If no suitable slot is available, an error message is displayed.

## 💻 Expected Output / Deliverables

The project provides:

- Console-based application
- Learner management
- Instructor management
- Lesson scheduling
- Clash detection
- Weekly timetable

## 🛠️ Technologies Used

- C++
- Object-Oriented Programming
- Structures
- Arrays
- Function Overloading
- Exception Handling
- Console Application

## ▶️ How to Run

Compile the program using a C++ compiler:

```bash
g++ DrivingSchool.cpp -o DrivingSchool
```

Run the program:

```bash
./DrivingSchool
```

## 📂 Project Files

```text
Driving-School-Lesson-Scheduler/
│
├── DrivingSchool.cpp
└── README.md
```

## 👨‍💻 Author

**Avinash Puri Goswami**

## 🎓 Project Type

Academic C++ / Object-Oriented Programming Project
