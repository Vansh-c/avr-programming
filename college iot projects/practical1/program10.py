

name = input("enter name: ") 
score1 = input("enter score1: ") 
score2 = input("enter score2: ") 
score3 = input('enter score3: ') 


def printInfo(name  , score1 , score2 , score3):
    print("minimum score : " , min(int(score1) , int(score2) , int(score3))) 
    print("highest score: " , max(int(score1) , int(score2) , int(score3)))
    print("average score: " , (float(score1) + float(score2) + float(score3)) / 3) 
    print("name: " , name) 

printInfo(name , score1 , score2, score3)