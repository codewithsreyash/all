#!/bin/bash

while true
do
    echo "=============================="
    echo "       DISK SPACE MENU"
    echo "=============================="
    echo "1. Disk Space Usage"
    echo "2. Total Space"
    echo "3. Used Space"
    echo "4. Available Space"
    echo "5. Usage Percentage"
    echo "6. Exit"

    echo "Enter your choice:"
    read choice

    case $choice in
        1)
            echo "Disk Space Usage:"
            df -h
            ;;
        2)
            echo "Total Space:"
            df -h --output=size
            ;;
        3)
            echo "Used Space:"
            df -h --output=used
            ;;
        4)
            echo "Available Space:"
            df -h --output=avail
            ;;
        5)
            echo "Usage Percentage:"
            df -h --output=pcent
            ;;
        6)
            echo "Exiting..."
            exit 0
            ;;
        *)
            echo "Invalid choice!"
            ;;
    esac

    echo ""
done
