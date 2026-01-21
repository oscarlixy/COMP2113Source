#!/bin/bash
#Usage: ./TestScript.sh <TestcasePath> <FileName (with .cpp)>

path=$1
ans=$2
Inputfiles=$(ls $path | grep /*.in)
if [ -e $2 ]
then
	g++ $ans -o ${ans%%.*}_Complied.o 2>debugmsg.txt
	mv ${ans%%.*}_Complied.o $path
	for Input in $Inputfiles
	do
		filename=${Input%%.*}
		echo "InputFile: $Input"
		outputfile=$(ls $path | grep -w $filename.out)
		echo "OutputFile: $outputfile"
		if [ -e $path/${ans%%.*}_Complied.o ]
		then
			echo ".o File detected.."
			echo "Now Start Compare..."
			./$path/${ans%%.*}_Complied.o < $path/$Input > $path/my${Input%%.*}output.txt
			result=$(diff --ignore-space-change $path/my${Input%%.*}output.txt $path/$outputfile)
			if [ ${#result} != 0 ]
			then
				echo -e "\033[31m Wrong ! \033[0m"
			else
				echo -e "\033[32m Correct! \033[0m"
			fi
		else
			echo "NO"
		fi
		echo "==============================="
	done
else
	echo "Cannot be compiled."
fi
