#!/bin/sh

calculate_area() {
  area=$(echo "scale=4; 3.14159 * $1 * $1" | bc)
  echo $area
}

calculate_circumference() {
  circumference=$(echo "scale=4; 2 * 3.14159 * $1" | bc)
  echo $circumference
}

echo Executing $0
echo $(/bin/ls | wc -l) files
wc -l $(/bin/ls)
echo "HOME="$HOME

echo "USER="$USER
echo "PATH="$PATH
echo "PWD="$PWD
echo "\$\$"=$$
user=`whoami`
numusers=`who | wc -l`
echo "Hi $user! There are $numusers users logged on."
if [ $user = "haydenleung" ]
then
echo "Now you can proceed!"
else
echo "Check who logged in!"
exit 1
fi
response="Yes"
while [ $response != "No" ]
do
echo "Enter radius of circle: "
read radius
if [ $(echo "$radius > 0" | bc) -eq 1 ]; 
then
area=$(calculate_area $radius)
circum=$(calculate_circumference $radius)
echo "The area of the circle is $area"
echo "The circumference of the circle is $circum"
else
echo "Error: The radius must be a positive number."
fi
echo "Would you like to repeat for another circle [Yes/No]?"
read response
done