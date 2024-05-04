students = ["Hermoine", "Harry", "Ron"]
student1 = {
    "Hermoine": "Gryffindor",
    "Harry": "Gryffindor",
    "Ron": "Gryffindor",
    "Draco": "Slytherin",
}
student2 = [
    {"name": "Hermoine", "house": "Gryffindor", "patronus": "Otter"},
    {"name": "Harry", "house": "Gryffindor", "patronus": "Stag"},
    {"name": "Ron", "house": "Gryffindor", "patronus": "Jack Russell terrier"},
    {"name": "Draco", "house": "Slytherin", "patronus": None},
]

for student in students:
    print(student)

for i in range(len(students)):
    print(i + 1, students[i])

for student in student1:
    print(student, student1[student], sep=", ")

for student in student2:
    print(student["name"], student["house"], student["patronus"], sep=", ")
