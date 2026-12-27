
num = 17 

isPrime = True 

def findsqrt(num):
    if(num == 0 or num == 1):
        return num 
    
    left = 1 
    right = num 

    while(left <= right):
        mid = int((left + right) / 2) 

        if(mid == int(num/mid)):
            return mid 

        if(mid > int(num/mid)):
            right = mid - 1 

        else :
            left = mid + 1


    return right


input_num = int(input("enter number: ")) 
thesqrt = findsqrt(input_num) 
isPrime = True

for i in range(2 , thesqrt + 1):
    if(input_num%i == 0 or input_num <=1):
        isPrime = False 
        break 


if(isPrime):
    print(f'{input_num} is a prime number') 
else:
    print(f"{input_num} is not a prime number") 


