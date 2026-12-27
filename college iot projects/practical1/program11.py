
n = int(input('enter number of words : ')) 

hindi_english = {} 

for i in range(n):
    hindi = input("enter hindi word: ") 
    english = input("enter english meeaning: ") 
    hindi_english[hindi] = english 

dict_list= [] 

print(hindi_english)

for key  in hindi_english:
    dict_list.append([key , hindi_english[key]]) 




print("\n\nlist of hindi -  english  pairs: " , dict_list)