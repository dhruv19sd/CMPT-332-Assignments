# A1-Phase1
# Group 10

# Name: Vidhi Dhorajia, Dhruv Dalwadi
# NSID: ojk162, pzd905
# Student no: 11331124, 11356773
# Course name: CMPT 332

#!/bin/bash

version = $1

if [ "$#" -lt 1 ]
then 
	echo "Please enter version of partA"

else
	if [ version = "A1" ]
	then 
		if [ "$#" == 4 ]
		then
			if [[ $2 != ^[0-9]+$ ]]
			then
				echo "input must be an integer";
			elif [[ "$3" != ^[0-9]+$ ]]
			then
				echo "input must be an integer";
			elif [[ "$4" != ^[0-9]+$ ]]
			then
				echo "input must be an integer";
			else
				./Part$version $2 $3 $4;
			fi
		else
			echo "Invalid number of arguements."

		fi
	fi
fi
