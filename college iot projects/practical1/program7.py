
input_str = input("enter string: ") 
print('input string: ' , input_str)
list_of_str = list(input_str) 
list_of_str.reverse() 

reversed_str = "".join(list_of_str) 

print("reversed string  : " , reversed_str)

isPalindrome = True

for i in range(len(input_str)):
   if(input_str[i] != reversed_str[i]):
      isPalindrome = False 
      break 


if(isPalindrome):
   print("given string  is palindrome") 

else:
   print("given  string is not palindrome")