
armstrong_no = [] 
start = int(input("enter starting point: ") )
ending = int(input("enter ending point: ") )

for i in range(start , ending+1):
    store_num = i 
    compare_num = i
    len_number = 0 
    sum = 0 

    while(i != 0 ):
       len_number +=1 
       i = int(i/10) 

    while(store_num != 0 ):
        sum += ((store_num%10)**len_number) 
        store_num = int(store_num/10)

    if(sum == compare_num):
        armstrong_no.append(compare_num) 


print("armstrong numbers: " , armstrong_no)


    

    
