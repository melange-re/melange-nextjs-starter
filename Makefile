SHELL := $(shell echo $$SHELL)

NIX_TARGET = path:.\#
NIX = nix
NIX_DEVELOP = $(NIX) develop -L $(NIX_TARGET)

.PHONY: shell setup dev build start lint melange clean

shell:
ifeq ($(IN_NIX_SHELL),)
	$(NIX_DEVELOP) --command $(SHELL)
else
	$(SHELL)
endif

setup:
ifeq ($(IN_NIX_SHELL),)
	$(NIX_DEVELOP) --command $(MAKE) --no-print-directory setup
else
	npm install
endif

dev:
ifeq ($(IN_NIX_SHELL),)
	$(NIX_DEVELOP) --command $(MAKE) --no-print-directory dev
else
	process-compose -t=false -f process-compose.yaml up --ordered-shutdown
endif

build:
ifeq ($(IN_NIX_SHELL),)
	$(NIX_DEVELOP) --command $(MAKE) --no-print-directory build
else
	dune build @melange
	npm run build
endif

start:
ifeq ($(IN_NIX_SHELL),)
	$(NIX_DEVELOP) --command $(MAKE) --no-print-directory start
else
	npm run start
endif

lint:
ifeq ($(IN_NIX_SHELL),)
	$(NIX_DEVELOP) --command $(MAKE) --no-print-directory lint
else
	npm run lint
endif

melange:
ifeq ($(IN_NIX_SHELL),)
	$(NIX_DEVELOP) --command $(MAKE) --no-print-directory melange
else
	dune build @melange
endif

clean:
	rm -rf _build nextjs-output node_modules
