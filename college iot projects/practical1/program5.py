
text = input("enter some string : ") 
replace_str = input("enter string  to be replaced: ") 
new_str = input("enter new string : ") 

print("curent old text: " , text) 

split_str = text.split(replace_str) 
modified_str = new_str.join(split_str) 

print("new text : " , modified_str)

