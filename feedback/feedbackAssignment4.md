# Assignment 4 — Factory Assembly Line

Grace Currier-Moritsugu (gcurrier-moritsugu)

I reviewed the module groups for your submitted testers independently. I used the identifiable cumulative implementation currently in your repository.

## AS41 — Utilities, Station

I checked both companion files for each module. The citations contain the required ownership statements. Citation locations: assignments/a4/Utilities.cpp:10, assignments/a4/Utilities.h:10; assignments/a4/Station.cpp:10, assignments/a4/Station.h:10.

**Logic deduction: 0.1/10 (1.0%).** I deducted 0.1 marks (1.0%) for keeping an unused id_generator alongside the separate nextId counter in Station.cpp:29-30. I would use the existing shared counter and remove the duplicate counter design.

Your code — `assignments/a4/Station.h:31-32`:

```cpp
            static inline std::size_t m_widthField = 0;
            static inline std::size_t id_generator;
```

Better code (example only):

```cpp
// Station.cpp, namespace scope:
std::size_t Station::id_generator = 0;
// In the constructor, replace nextId and its assignment:
m_id = static_cast<int>(++id_generator);
```

Quality deductions: ownership 0.0, formatting 0.0, naming 0.0, logic 0.1; total 0.1/4.0. Separate borrowing deduction 0.0. Raw score 9.9/10; rounded tester mark 9.9/10.



## AS42 — CustomerOrder

I checked both companion files for each module. The citations contain the required ownership statements. Citation locations: assignments/a4/CustomerOrder.cpp:10, assignments/a4/CustomerOrder.h:10.

I found no additional code-quality deduction for this tester.

Quality deductions: ownership 0.0, formatting 0.0, naming 0.0, logic 0.0; total 0.0/4.0. Separate borrowing deduction 0.0. Raw score 10.0/10; rounded tester mark 10.0/10.



I found no submission indicator for AS43. Its modules, if present elsewhere, do not earn marks for this unsubmitted tester.

| Tester | Status | Raw /10 | Tester mark /10 | Original indicator | Blackboard entry | Weight | Contribution |
|---|---|---:|---:|---:|---:|---:|---:|
| AS41 | Submitted; released | 9.9 | 9.9 | 1 | 9.9 | 15% | 1.485 |
| AS42 | Submitted; released | 10.0 | 10.0 | 1 | 10.0 | 25% | 2.500 |
| AS43 | No submission | 0.0 | 0 | 0 | 0 | 60% | 0.000 |

**Your Assignment 4 mark is 3.99/10.** I calculated it as (9.9 × 0.15) + (10.0 × 0.25) + (0 × 0.60) = 3.985, rounded half-up to 3.99. Missing submissions keep their original weights and contribute zero.

I appreciate the ownership citations recorded above. I would focus on the specific changes I have illustrated. Keep using the module groups to organize your work, and check the examples above as you refine your coding habits.