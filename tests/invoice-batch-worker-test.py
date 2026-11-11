"""P0 contracts against the real child process; fixtures contain no customer data."""
import hashlib
import importlib.util
import json
import os
from pathlib import Path
import subprocess
import sys
import tempfile
import unittest
from pypdf import PdfReader, PdfWriter
from pypdf.generic import DecodedStreamObject, NameObject, DictionaryObject, ArrayObject, NumberObject, TextStringObject

spec = importlib.util.spec_from_file_location('existing_pdf_fixture', Path(__file__).with_name('invoice-processing-pdf-test.py'))
fixture = importlib.util.module_from_spec(spec)
spec.loader.exec_module(fixture)

class BatchWorker(unittest.TestCase):
    def setUp(self):
        self.directory = tempfile.TemporaryDirectory(prefix='invoice-batch-')
        self.addCleanup(self.directory.cleanup)
        self.root = Path(self.directory.name)
        self.a = self.root / 'source.pdf'
        fixture.pdf(self.a, ['First 12345.67', 'Second -25.50'])

    def call(self, operation, inputs, **options):
        request = dict(schemaVersion=1, requestId='batch-test', operation=operation,
                       inputs=[str(p) for p in inputs], **options)
        run = subprocess.run([os.environ['INVOICE_TEST_WORKER']], input=json.dumps(request).encode(),
                             capture_output=True, timeout=20)
        result = json.loads(run.stdout)
        self.assertEqual(result['requestId'], request['requestId'])
        self.assertEqual(run.returncode, 0 if result['ok'] else 1)
        events = [json.loads(line) for line in run.stderr.splitlines() if line.startswith(b'{')]
        return result, events

    def test_inspection_retains_good_rows_around_bad_file(self):
        bad = self.root / 'broken.pdf'
        bad.write_bytes(b'broken')
        result, events = self.call('inspectBatch', [self.a, bad, self.a])
        self.assertTrue(result['ok'])
        self.assertEqual([r['ok'] for r in result['files']], [True, False, True])
        self.assertEqual([r['index'] for r in result['files']], [0, 1, 2])
        self.assertEqual(result['files'][2]['duplicateOf'], 0)
        self.assertEqual(result['files'][0]['sha256'], hashlib.sha256(self.a.read_bytes()).hexdigest())
        self.assertEqual([e['completed'] for e in events], [1, 2, 3])

    def test_explicit_duplicate_policy_preserves_pages(self):
        rejected, _ = self.call('merge', [self.a, self.a], output=str(self.root/'rejected.pdf'))
        self.assertFalse(rejected['ok'])
        allowed, _ = self.call('merge', [self.a, self.a], allowDuplicates=True,
                               output=str(self.root/'allowed.pdf'))
        self.assertTrue(allowed['ok'])
        self.assertEqual(allowed['pages'], 4)
        reread, _ = self.call('inspect', [self.root/'allowed.pdf'])
        self.assertEqual(reread['pages'], 4)

    def test_changed_content_never_publishes(self):
        fingerprint = hashlib.sha256(self.a.read_bytes()).hexdigest()
        fixture.pdf(self.a, ['Replaced invoice'])
        output = self.root/'changed.pdf'
        result, _ = self.call('merge', [self.a], expectedHashes=[fingerprint], output=str(output))
        self.assertFalse(result['ok'])
        self.assertFalse(output.exists())

    def test_inspection_reports_whole_batch_page_limit(self):
        result, _ = self.call('inspectBatch', [self.a] * 100)
        self.assertTrue(result['ok'])
        self.assertEqual(result['pages'], 200)
        self.assertEqual(result['batchError'], '')
        b = self.root/'three.pdf'
        fixture.pdf(b, ['1', '2', '3'])
        result, _ = self.call('inspectBatch', [self.a] * 99 + [b])
        self.assertTrue(result['ok'])
        self.assertEqual(result['pages'], 201)
        self.assertTrue(result['batchError'])

    def test_crop_preserves_all_text_and_original_bytes(self):
        original = self.a.read_bytes()
        output = self.root/'crop.pdf'
        result, _ = self.call('merge', [self.a], smartCrop=True, output=str(output))
        self.assertTrue(result['ok'], result)
        self.assertEqual(len(result['cropResults']), 2)
        before, after = PdfReader(self.a), PdfReader(output)
        for source, target in zip(before.pages, after.pages):
            self.assertEqual(source.extract_text(), target.extract_text())
            self.assertLess(float(target.mediabox.height), float(source.mediabox.height))
        self.assertEqual(self.a.read_bytes(), original)

    def test_crop_rotated_page_falls_back_explicitly(self):
        writer = PdfWriter()
        writer.add_page(PdfReader(self.a).pages[0].rotate(90))
        rotated = self.root/'rotated.pdf'
        with rotated.open('wb') as stream:
            writer.write(stream)
        output = self.root/'rotation-output.pdf'
        result, _ = self.call('merge', [rotated], smartCrop=True, output=str(output))
        self.assertTrue(result['ok'], result)
        self.assertIn('保留原页', result['cropResults'][0]['message'])
        self.assertEqual(PdfReader(output).pages[0].mediabox, PdfReader(rotated).pages[0].mediabox)

    def test_cropped_nup_preserves_text_for_both_orientations(self):
        for per_page in (2, 4):
            for landscape in (False, True):
                output = self.root/f'crop-{per_page}-{landscape}.pdf'
                result, _ = self.call('merge', [self.a], smartCrop=True, pagesPerSheet=per_page,
                                      landscape=landscape, output=str(output))
                self.assertTrue(result['ok'], result)
                reader = PdfReader(output)
                text = ''.join(page.extract_text() for page in reader.pages)
                self.assertIn('First 12345.67', text)
                self.assertIn('Second -25.50', text)
                self.assertEqual(len(reader.pages), 1)
                self.assertAlmostEqual(float(reader.pages[0].mediabox.width), 842 if landscape else 595, places=0)

    def test_crop_keeps_distant_stamp_qr_and_second_ticket_bounds(self):
        writer = PdfWriter()
        page = writer.add_page(PdfReader(self.a).pages[0])
        stream = DecodedStreamObject()
        # QR-like blocks at the upper right, red stamp at bottom, second ticket box.
        drawing = b'\n0 0 0 rg 500 700 30 30 re f\n1 0 0 RG 2 w 50 30 70 20 re S\n0 0 0 RG 50 200 480 180 re S\n'
        stream.set_data(page.get_contents().get_data() + drawing)
        page[NameObject('/Contents')] = writer._add_object(stream)
        source = self.root/'distant-content.pdf'
        with source.open('wb') as file:
            writer.write(file)
        original = source.read_bytes()
        output = self.root/'distant-crop.pdf'
        result, _ = self.call('merge', [source], smartCrop=True, output=str(output))
        self.assertTrue(result['ok'], result)
        box = PdfReader(output).pages[0].mediabox
        self.assertLessEqual(float(box.left), 38)
        self.assertLessEqual(float(box.bottom), 18)
        self.assertGreaterEqual(float(box.right), 542)
        self.assertGreaterEqual(float(box.top), 742)
        self.assertEqual(source.read_bytes(), original)

    def test_white_page_background_does_not_prevent_real_whitespace_crop(self):
        writer = PdfWriter()
        page = writer.add_page(PdfReader(self.a).pages[0])
        stream = DecodedStreamObject()
        stream.set_data(b'1 1 1 rg 0 0 595 842 re f\n0 0 0 rg\n' + page.get_contents().get_data())
        page[NameObject('/Contents')] = writer._add_object(stream)
        source = self.root/'background.pdf'
        with source.open('wb') as file:
            writer.write(file)
        result, _ = self.call('merge', [source], smartCrop=True, output=str(self.root/'background-output.pdf'))
        self.assertTrue(result['ok'], result)
        self.assertIn('已裁去', result['cropResults'][0]['message'])
        self.assertLess(float(PdfReader(self.root/'background-output.pdf').pages[0].mediabox.height), 100)

    def test_faint_edge_lines_and_small_text_are_retained(self):
        writer = PdfWriter(); page = writer.add_page(PdfReader(self.a).pages[0])
        stream = DecodedStreamObject()
        stream.set_data(b'1 1 1 rg 0 0 595 842 re f\n0 0 0 rg\n' + page.get_contents().get_data() +
                        b'\n0.996078 0.996078 0.996078 RG 0.1 w 8 15 m 587 15 l S\nBT /F1 1 Tf 10 40 Td (tiny edge) Tj ET\n')
        page[NameObject('/Contents')] = writer._add_object(stream)
        source=self.root/'faint.pdf'
        with source.open('wb') as file: writer.write(file)
        output=self.root/'faint-output.pdf'
        result,_=self.call('merge',[source],smartCrop=True,output=str(output))
        self.assertTrue(result['ok'],result)
        box=PdfReader(output).pages[0].mediabox
        self.assertLessEqual(float(box.left),8); self.assertLessEqual(float(box.bottom),15)
        self.assertGreaterEqual(float(box.right),587)
        self.assertIn('tiny edge',PdfReader(output).pages[0].extract_text())

    def test_existing_cropbox_normalizes_a4_without_losing_visible_content(self):
        writer=PdfWriter(); page=writer.add_page(PdfReader(self.a).pages[0])
        page.cropbox.lower_left=(0,432); page.cropbox.upper_right=(595,842)
        stream=DecodedStreamObject();stream.set_data(page.get_contents().get_data()+b'\n0 0 0 RG 1 w 12 444 571 386 re S\n')
        page[NameObject('/Contents')]=writer._add_object(stream)
        source=self.root/'cropbox.pdf'
        with source.open('wb') as file: writer.write(file)
        output=self.root/'cropbox-output.pdf'
        result,_=self.call('merge',[source],smartCrop=True,output=str(output))
        self.assertTrue(result['ok'],result)
        self.assertIn('原裁切框',result['cropResults'][0]['message'])
        self.assertEqual(PdfReader(output).pages[0].mediabox, PdfReader(source).pages[0].cropbox)

    def test_transparent_edge_image_is_not_treated_as_blank(self):
        writer=PdfWriter();page=writer.add_page(PdfReader(self.a).pages[0])
        mask=DecodedStreamObject(); mask.set_data(bytes([1])*100)
        mask.update({NameObject('/Type'):NameObject('/XObject'),NameObject('/Subtype'):NameObject('/Image'),NameObject('/Width'):NumberObject(10),NameObject('/Height'):NumberObject(10),NameObject('/BitsPerComponent'):NumberObject(8),NameObject('/ColorSpace'):NameObject('/DeviceGray')})
        image=DecodedStreamObject();image.set_data(bytes([0])*300)
        image.update({NameObject('/Type'):NameObject('/XObject'),NameObject('/Subtype'):NameObject('/Image'),NameObject('/Width'):NumberObject(10),NameObject('/Height'):NumberObject(10),NameObject('/BitsPerComponent'):NumberObject(8),NameObject('/ColorSpace'):NameObject('/DeviceRGB'),NameObject('/SMask'):writer._add_object(mask)})
        page['/Resources'][NameObject('/XObject')]=DictionaryObject({NameObject('/Im1'):writer._add_object(image)})
        stream=DecodedStreamObject();stream.set_data(page.get_contents().get_data()+b'\nq 10 0 0 10 20 20 cm /Im1 Do Q\n')
        page[NameObject('/Contents')]=writer._add_object(stream)
        source=self.root/'transparent.pdf'
        with source.open('wb') as file:writer.write(file)
        output=self.root/'transparent-output.pdf'
        result,_=self.call('merge',[source],smartCrop=True,output=str(output))
        self.assertTrue(result['ok'],result)
        box=PdfReader(output).pages[0].mediabox
        self.assertLessEqual(float(box.left),20);self.assertLessEqual(float(box.bottom),20)

    def test_oversized_page_falls_back_before_bitmap_allocation(self):
        writer=PdfWriter();page=writer.add_page(PdfReader(self.a).pages[0]);page.mediabox.upper_right=(3000,3000)
        source=self.root/'huge.pdf'
        with source.open('wb') as file:writer.write(file)
        output=self.root/'huge-output.pdf'
        result,_=self.call('merge',[source],smartCrop=True,output=str(output))
        self.assertTrue(result['ok'],result)
        self.assertIn('上限',result['cropResults'][0]['message'])
        self.assertEqual(PdfReader(output).pages[0].mediabox,PdfReader(source).pages[0].mediabox)

    def test_inspection_size_budget_is_explicit_and_keeps_rows(self):
        large = self.root/'oversized.pdf'
        with large.open('wb') as file:
            file.truncate(50 * 1024 * 1024 + 1)
        result, _ = self.call('inspectBatch', [self.a, large, self.a])
        self.assertEqual([row['ok'] for row in result['files']], [True, False, True])
        self.assertTrue(result['batchError'])

    def test_annotation_appearance_is_preserved_or_nup_rejected(self):
        for subtype in ('Stamp', 'Widget', 'FreeText'):
            writer = PdfWriter(); page = writer.add_blank_page(width=595, height=842)
            appearance = DecodedStreamObject(); appearance.set_data(b'1 0 0 rg 0 0 100 100 re f')
            appearance.update({NameObject('/Type'):NameObject('/XObject'), NameObject('/Subtype'):NameObject('/Form'),
                               NameObject('/BBox'):ArrayObject([NumberObject(v) for v in [0,0,100,100]])})
            annotation = DictionaryObject({NameObject('/Type'):NameObject('/Annot'), NameObject('/Subtype'):NameObject('/'+subtype),
                NameObject('/F'):NumberObject(4), NameObject('/Rect'):ArrayObject([NumberObject(v) for v in [50,50,150,150]]),
                NameObject('/AP'):DictionaryObject({NameObject('/N'):writer._add_object(appearance)})})
            if subtype == 'Widget':
                annotation.update({NameObject('/FT'):NameObject('/Tx'), NameObject('/T'):TextStringObject('TestAmount'), NameObject('/V'):TextStringObject('12345.67')})
                font = DictionaryObject({NameObject('/Type'):NameObject('/Font'), NameObject('/Subtype'):NameObject('/Type1'), NameObject('/BaseFont'):NameObject('/Helvetica')})
                appearance[NameObject('/Resources')] = DictionaryObject({NameObject('/Font'):DictionaryObject({NameObject('/F1'):writer._add_object(font)})})
                appearance.set_data(b'0 0 0 rg BT /F1 12 Tf 5 40 Td (12345.67) Tj ET')
            page[NameObject('/Annots')] = ArrayObject([writer._add_object(annotation)])
            source = self.root/f'{subtype}.pdf'
            with source.open('wb') as file: writer.write(file)
            original = self.root/f'{subtype}-original.pdf'
            result, _ = self.call('merge',[source],smartCrop=True,output=str(original))
            self.assertTrue(result['ok'], result)
            saved = PdfReader(original).pages[0]['/Annots'][0].get_object()['/AP']['/N'].get_object().get_data()
            self.assertEqual(saved, appearance.get_data())
            if subtype == 'Widget':
                self.assertEqual(PdfReader(original).pages[0]['/Annots'][0].get_object()['/V'], '12345.67')
            for pages in (2,4):
                output = self.root/f'{subtype}-{pages}.pdf'
                result, _ = self.call('merge',[source],pagesPerSheet=pages,smartCrop=True,output=str(output))
                self.assertFalse(result['ok'], (subtype,pages,result))
                self.assertEqual(result['fileIndex'], 0)
                self.assertEqual(result['page'], 1)
                self.assertFalse(output.exists())

    def test_encrypted_and_unsupported_rows_do_not_hide_valid_files(self):
        encrypted = self.root/'encrypted.pdf'; writer = PdfWriter()
        writer.add_page(PdfReader(self.a).pages[0]); writer.encrypt('synthetic-test-password')
        with encrypted.open('wb') as file: writer.write(file)
        unsupported = self.root/'example.ofd'; unsupported.write_bytes(b'synthetic unsupported OFD')
        result, _ = self.call('inspectBatch', [encrypted,self.a,unsupported])
        self.assertEqual([row['ok'] for row in result['files']], [False,True,False])
        self.assertTrue(result['files'][0]['error']); self.assertTrue(result['files'][2]['error'])

    def test_exact_size_boundaries_and_file_count(self):
        exact = self.root/'exact-50MiB.pdf'; exact.write_bytes(self.a.read_bytes())
        with exact.open('ab') as file: file.truncate(50*1024*1024)
        result, _ = self.call('inspectBatch', [exact,exact])
        self.assertTrue(all(row['ok'] for row in result['files']), result)
        self.assertEqual(result['batchError'], '')
        result, _ = self.call('inspectBatch', [exact,exact,self.a])
        self.assertEqual([row['ok'] for row in result['files']], [True,True,False])
        self.assertTrue(result['batchError'])
        result, _ = self.call('inspectBatch', [self.a]*101)
        self.assertFalse(result['ok'])

if __name__ == '__main__':
    unittest.main(testRunner=unittest.TextTestRunner(stream=sys.stdout, verbosity=2))
