PY = $(shell which python3)
PSPDEV = $(shell psp-config --pspdev-path)
BUILDTOOLS = $(PSPDEV)/share/psp-cfw-sdk/build-tools
LANGFOLDER = Extras/Language/Translations/resources

.PHONY: dist Core Language



all: dist Core Language
	$(PY) $(BUILDTOOLS)/pack/pack.py -p dist/FLASH150.ARK flash150.txt -s
	echo "Done!"


dist:
	mkdir -p dist


Core:
	make -C Core/Rebootex/Rebootex150
	make -C Core/SystemControl150
	make -C Core/VSHControl150
	make -C Core/VSHMenu150
	make -C Core/Recovery150
	make -C Core/MSIPL/mainbinex
	make -C Core/MSIPL/stage1


Language:
	$(PY) $(BUILDTOOLS)/pftools/bdf_to_pf.py $(LANGFOLDER)/satelite_chs_utf8.txt Extras/Language/quan.bdf $(LANGFOLDER)/satelite_chs.txt $(LANGFOLDER)/CHS.pf
	$(PY) $(BUILDTOOLS)/pftools/bdf_to_pf.py $(LANGFOLDER)/satelite_cht_utf8.txt Extras/Language/quan.bdf $(LANGFOLDER)/satelite_cht.txt $(LANGFOLDER)/CHT.pf
	$(PY) $(BUILDTOOLS)/pftools/bdf_to_pf.py $(LANGFOLDER)/satelite_jp_utf8.txt Extras/Language/quan.bdf $(LANGFOLDER)/satelite_jp.txt $(LANGFOLDER)/JP.pf
	$(PY) $(BUILDTOOLS)/pftools/bdf_to_pf.py $(LANGFOLDER)/satelite_kr_utf8.txt Extras/Language/quan.bdf $(LANGFOLDER)/satelite_kr.txt $(LANGFOLDER)/KR.pf
	$(PY) $(BUILDTOOLS)/pack/pkg-res.py Extras/Language LANG150.ARK
	mv Extras/Language/Translations/LANG150.ARK dist/


clean:
	make -C Core/Rebootex/Rebootex150 clean
	make -C Core/SystemControl150 clean
	make -C Core/VSHControl150 clean
	make -C Core/VSHMenu150 clean
	make -C Core/Recovery150 clean
	make -C Core/MSIPL/mainbinex clean
	make -C Core/MSIPL/stage1 clean
	rm -rf dist
