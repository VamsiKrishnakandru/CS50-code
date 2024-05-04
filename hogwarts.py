students = ["Hermoine", "Harry", "Ron"]
student1 = {
    "Hermoine": "Gryffindor",
    "Harry": "Gryffindor",
    "Ron": "Gryffindor",
    "Draco": "Slytherin",
}

for student in students:
    print(student)

for i in range(len(students)):
    print(i + 1, students[i])

for student in student1:
    print(student, student1[student], sep=", ")

