# make        build slides.pdf
# make clean  remove auxiliary files, keep the PDF
# make distclean  remove the PDF as well

LATEXMK = latexmk
LATEXMKFLAGS = -pdf -interaction=nonstopmode -halt-on-error
MAIN = slides

.PHONY: all clean distclean FORCE

all: $(MAIN).pdf

# latexmk decides itself whether a rebuild is needed
$(MAIN).pdf: FORCE
	$(LATEXMK) $(LATEXMKFLAGS) $(MAIN).tex

clean:
	$(LATEXMK) -c $(MAIN).tex
	$(RM) $(MAIN).nav $(MAIN).snm $(MAIN).vrb $(MAIN).bbl

distclean: clean
	$(RM) $(MAIN).pdf
