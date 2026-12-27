

marks = [] 

for i in range(5):
    marks.append(input(f"enter marks of subject{i+1}: ")) 

sum = 0 
marks_len = len(marks)

for i in range(5):
    sum += int(marks[i] )

print('average = ' , sum/marks_len)