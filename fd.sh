#!/bin/bash

while true
do
    echo " "
    echo "=============================="
    echo " FILE & DIRECTORY OPERATIONS MENU"
    echo "=============================="
    echo "1. Create a file"
    echo "2. Create a directory"
    echo "3. List files/directories"
    echo "4. Copy a file"
    echo "5. Move/Rename a file"
    echo "6. Delete a file"
    echo "7. Display file content"
    echo "8. Check if file exists"
    echo "9. Display file permissions"
    echo "10. Search a file"
    echo "11. Exit"
    echo "------------------------------"

    echo -n "Enter your choice: "
    read choice

    case $choice in
        1)
            echo -n "Enter file name to create: "
            read fname
            touch "$fname"
            echo "File '$fname' created successfully."
            ;;
        2)
            echo -n "Enter directory name to create: "
            read dname
            mkdir "$dname"
            echo "Directory '$dname' created successfully."
            ;;
        3)
            echo -n "Enter path to list (. for current): "
            read path
            ls -l "$path"
            ;;
        4)
            echo -n "Enter source file: "
            read src
            echo -n "Enter destination: "
            read dest
            cp "$src" "$dest"
            echo "File copied from '$src' to '$dest'."
            ;;
        5)
            echo -n "Enter source file: "
            read src
            echo -n "Enter new name/destination: "
            read dest
            mv "$src" "$dest"
            echo "File moved/renamed to '$dest'."
            ;;
        6)
            echo -n "Enter file name to delete: "
            read fname
            rm -i "$fname"
            echo "File '$fname' deleted."
            ;;
        7)
            echo -n "Enter file name to view: "
            read fname
            cat "$fname"
            ;;
        8)
            echo -n "Enter file name to check: "
            read fname

            if [ -e "$fname" ]; then
                echo "File '$fname' exists."
            else
                echo "File '$fname' does not exist."
            fi
            ;;
        9)
            echo -n "Enter file name: "
            read fname
            ls -l "$fname"
            ;;
        10)
            echo -n "Enter file name to search: "
            read fname
            echo -n "Enter directory to search in: "
            read dir
            find "$dir" -name "$fname"
            ;;
        11)
            echo "Exiting... Goodbye!"
            exit 0
            ;;
        *)
            echo "Invalid choice! Please try again."
            ;;
    esac

    echo ""
done
