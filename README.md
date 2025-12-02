# EECS 348 Lab 13 - Debugging and Testing

## Q1: Is there a fault? Where?
Yes. The loop starts at i = 1:
for (int i = 1; i < attendance_records.size(); ++i)
This skips index 0 (lecture 1), so the first lecture is never counted.

## Q2: Test case that does NOT execute the fault
Not possible while following the spec (10 lectures). With size 10, the loop always executes.

## Q3: Executes the fault but does NOT result in an error state
[1, 1, 1, 0, 1, 0, 1, 1, 1, 1]

## Q4: Error state but NOT a failure
[0, 1, 1, 1, 0, 1, 1, 1, 1, 1]

## Q5: Failure
[0, 1, 1, 0, 1, 1, 1, 0, 1, 1]

