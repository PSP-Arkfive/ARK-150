PY = $(shell which python3)
PSPDEV = $(shell psp-config --pspdev-path)
BUILDTOOLS = $(PSPDEV)/share/psp-cfw-sdk/build-tools
LANGFOLDER = Resources/Language/Translations/resources

.PHONY: dist Core Language



all: dist Core Language
	$(PY) $(BUILDTOOLS)/pack/pack.py -p dist/FLASH150.ARK flash150.txt -s
	echo "Done!"


dist:
	mkdir -p dist


Core:
	make -C Rebootex/Rebootex150
	make -C Rebootex/Rebootex660/nand
	make -C Rebootex/Rebootex660/msdc
	make -C Rebootex/Rebootex660/mstt
	make -C SystemControl150
	make -C VSHControl150
	make -C VSHMenu150
	make -C Recovery150
	make -C MSIPL/mainbinex
	make -C MSIPL/stage1


Language:
	$(PY) $(BUILDTOOLS)/pftools/bdf_to_pf.py $(LANGFOLDER)/satelite_chs_utf8.txt Resources/Language/quan.bdf $(LANGFOLDER)/satelite_chs.txt $(LANGFOLDER)/CHS.pf
	$(PY) $(BUILDTOOLS)/pftools/bdf_to_pf.py $(LANGFOLDER)/satelite_cht_utf8.txt Resources/Language/quan.bdf $(LANGFOLDER)/satelite_cht.txt $(LANGFOLDER)/CHT.pf
	$(PY) $(BUILDTOOLS)/pftools/bdf_to_pf.py $(LANGFOLDER)/satelite_jp_utf8.txt Resources/Language/quan.bdf $(LANGFOLDER)/satelite_jp.txt $(LANGFOLDER)/JP.pf
	$(PY) $(BUILDTOOLS)/pftools/bdf_to_pf.py $(LANGFOLDER)/satelite_kr_utf8.txt Resources/Language/quan.bdf $(LANGFOLDER)/satelite_kr.txt $(LANGFOLDER)/KR.pf
	$(PY) $(BUILDTOOLS)/pack/pkg-res.py Resources/Language LANG150.ARK
	mv Resources/Language/Translations/LANG150.ARK dist/


clean:
	make -C Rebootex/Rebootex150 clean
	make -C Rebootex/Rebootex660/nand clean
	make -C Rebootex/Rebootex660/msdc clean
	make -C Rebootex/Rebootex660/mstt clean
	make -C SystemControl150 clean
	make -C VSHControl150 clean
	make -C VSHMenu150 clean
	make -C Recovery150 clean
	make -C MSIPL/mainbinex clean
	make -C MSIPL/stage1 clean
	rm -rf dist
