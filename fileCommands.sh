#!/bin/bash

while true
do
    echo "----FILE OPERATIONS------"
    echo "1) Create Folder"
    echo "2) Delete Folder"
    echo "3) Create file"
    echo "4) Delete file"
    echo "5) Copy contents to another file"
    echo "6) Rename File"
    echo "7) List all"
    echo "8) Print current directory"
    echo "9) Create file using cat"
    echo "10) Set permissions"
    echo "11) Exit"
    
    echo "Enter your choice: "
    read choice
    
    case $choice in
        
        1)
            echo "Enter the name of the folder to create: "
            read folder
            
            mkdir "$folder"
            ;;
            
        2)
        
            echo "Enter the name of the folder to delete: "
            read folder
            
            rmdir "$folder"
            ;;
            
        3) 
            echo "Enter the name of the file to create: "
            read file
            
            touch "$file"
            ;;
            
        4) 
            echo "Enter the name of the file to delete: "
            read file
            
            rm "$file"
            ;;
            
        5) 
            echo "Enter the name of source file: "
            read sfile 
            echo "Enter the name of destination file: "
            read dfile  
            
            cp "$sfile" "$dfile"
            ;;
        6) 
            echo "Enter the name of file: "
            read sfile 
            echo "Enter the new name of file: "
            read dfile  
            
            mv "$sfile" "$dfile"
            ;;
            
        7) echo "Listing"
           ls -l
           ;;
            
        8) echo "Current Directory: "
           pwd
           ;;
          
        9)
            echo "Enter the file name to create using cat: "
            read file
            echo "Enter file content. Press Ctrl+D to save:"
            cat > "$file"
            echo "File '$file' created using cat."
            ;;
        
        10)
             read -p "Enter the file/folder name to set fixed permissions: " file
             if [ -e "$file" ];then
                 chmod 744 "$file"
                 echo "Permissions of '$file' set to 744 (Owner: rwx, Group: r, Others: r)"
             else
                echo "File/folder does not exist!"
             fi
             ;;
        
        11) echo "Exiting "
           exit 0
           ;;
            
        *) echo "Invalid Entry"
            
    esac
done

# Linux permissions can also be set with numbers:
# | Permission | Value |
# | ---------- | ----- |
# | read (r)   | 4     |
# | write (w)  | 2     |
# | execute(x) | 1     |

# if [ -e "$file" ]; then
#     rm "$file"
# else
#     echo "File does not exist!"
# fi
