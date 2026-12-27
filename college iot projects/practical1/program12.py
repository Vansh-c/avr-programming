

f = open("student.txt" , 'w') 

for i in range(5):
    print('enter details  for student '  , i +1) 
    enno = input("enter enrollment number: ") 
    name = input("enter name : ") 
    age = input("enter age: ") 
    email = input("enter email: ") 


    f.write(f"enno: {enno} , name: {name} , age: {age} , email: {email}\n")



print("\nfollowing are details of students: \n")
f = open("student.txt" , 'r') 
print(f.read()) 
f.close() 