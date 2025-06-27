.PHONY: test

test:
	bake test/main.c
	bake test/dijkstra.c
	bake test/a_star.c
