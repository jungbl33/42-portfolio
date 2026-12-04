UV ?= uv

.PHONY: install run debug clean lint lint-strict package

install:
	$(UV) sync

run:
	$(UV) run python a_maze_ing.py config.txt

debug:
	$(UV) run python -m pdb a_maze_ing.py config.txt

clean:
	rm -rf __pycache__ mazegen/__pycache__ .mypy_cache build mazegen.egg-info

lint:
	$(UV) run flake8 .
	$(UV) run mypy . --warn-return-any --warn-unused-ignores --ignore-missing-imports --disallow-untyped-defs --check-untyped-defs

lint-strict:
	$(UV) run flake8 .
	$(UV) run mypy . --strict

package:
	$(UV) build --no-sources --wheel --out-dir .
