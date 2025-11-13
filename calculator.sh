#!/bin/bash

echo "Enter first number: "
read num1
    
echo "Enter secound number: "
read num2
    
while true
do 
    
    echo "Menu: "
    echo "1) Addition (+)"
    echo "2) Subtraction (-)"
    echo "3) Multiplication (*)"
    echo "4) Division (/)"
    echo "5) Modulus (%)"
    echo "6) Exit "
    echo "Select Option"
    read choice
    
    case $choice in
    
        1) echo "Addition is: $((num1 + num2)) "
        ;;
        
        2) echo "Subtraction is: $((num1 - num2)) "
        ;;
        
        3)echo "Multiplication is: $((num1 * num2)) "
        ;;
        
        4)
        if [ $num2 -eq 0 ]
        then 
            echo "Error Dividing by 0 !! "
        
        else 
            echo "Division is: $((num1 / num2)) "
        fi
        ;;
        
        5)echo "Remainder is: $((num1 % num2)) "
        ;;
        
        6)echo "Exiting !!"
        exit 0
        ;;
        
        *) echo "Invalid choice"
        ;;
        
        
    esac
done 