#!/bin/bash
# A1-Phase3
# Group 10
# Name: Vidhi Dhorajia, Dhruv Dalwadi
# NSID: ojk162, pzd905
# Student no: 11331124, 11356773
# Course name: CMPT 332
ARCHITECT=$(uname -s)
executable_name='./partA2'
if [ $# -lt 1 ]
then
    echo "Please enter the version of partA."
    exit 1
fi

if [[ $ARCHITECT == 'Linux' ]]
then
    if [[ $1 == 'partA1' ]]
	then
        echo "PartA1 is only executable on Windows."
        exit 1
    else
        if [[ $1 == 'partA2' ] || [ $1 == 'partA3' ] || [ $1 == 'partA4' ]]
		then
            executable_name="./$1"
        else
            echo "You wrote the wrong version name, please check and try again."
            exit 1
        fi
    fi
else
    if [[ $1 == 'partA1' ]]
	then
        executable_name="./partA1"
    else
        echo "$1 can only run on Linux."
        exit 1
    fi
fi
while read line
do
    LINE=1
    i=0
	c=0
    for c in $line
	do
        if [ $c -gt 0 ] 2>/dev/null
		then
            ((i++))
        else
            LINE=0
        fi
    done

    	if [[ $i -eq 3 && $LINE -eq 1 ]]
		then
        	echo "$line"
        	$executable_name $line
    	else
        	echo "$line Give the right input"
    	fi
done
