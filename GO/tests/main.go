package main

import (
	"fmt"
	"os"
)

func main() {
	printName([]string{os.Args[1]})
}

func printName(x []string) {
	for _, letter := range x {
		fmt.Printf("\n", letter)
	}
}
