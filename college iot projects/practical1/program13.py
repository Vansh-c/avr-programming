import sqlite3 

conn = sqlite3.connect("students.db") 
cursor = conn.cursor() 


conn.execute("""
CREATE TABLE IF NOT EXISTS student(
   enrollment_no TEXT , 
   name TEXT , 
   age INTEGER , 
   email TEXT
)
""")


print("enter information about 5  students ") 

for i in range(5):
    enno = input(f"enter enrollment number of student{i+1}: ") 
    name = input(f"enter name of student{i+1}: ") 
    age = input(f'enter age of student{i+1}: ')
    email = input(f'enter email of student{i+1}: ') 


    cursor.execute("insert into student(enrollment_no , name , age , email) values(? , ?, ? , ?)", (enno , name , age , email)) 

conn.commit() 



print("\n\n\n") 

print("the information of  student in table are ..... ") 
print() 

cursor.execute("select * from student") 
all_student_info = cursor.fetchall() 

for info in all_student_info:
    print(f"enno: {info[0]} , name: {info[1]} , age: {info[2]} , email: {info[3]}")


    