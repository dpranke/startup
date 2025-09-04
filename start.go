package main

import (
	"fmt"
	"os"
	"os/exec"
	"strconv"
	"time"
)

func main() {
	start := time.Now().UnixNano()

	envval, set := os.LookupEnv("START")
	if set {
		caller, _ := strconv.ParseInt(envval, 10, 64)
		fmt.Printf("start %.6f secs\n", float64(start-caller)/1e9)
		os.Exit(0)
	}

	os.Setenv("START", strconv.FormatInt(start, 10))
	cmd := exec.Command(os.Args[1], os.Args[2:]...)
	cmd.Stdin = os.Stdin
	cmd.Stdout = os.Stdout
	cmd.Stderr = os.Stderr

	err := cmd.Start()
	if err != nil {
		fmt.Fprintln(os.Stderr, "cmd.Start() failed: ", err)
		os.Exit(1)
	}

	spawn := time.Now().UnixNano()
	fmt.Printf("spawn %.6f secs\n", float64(spawn-start)/1e9)

	err = cmd.Wait()
	if err != nil {
		fmt.Fprintln(os.Stderr, "cmd.Wait() failed: ", err)
		os.Exit(1)
	}

	end := time.Now().UnixNano()
	fmt.Printf("total %.6f secs\n", float64(end-start)/1e9)
}
