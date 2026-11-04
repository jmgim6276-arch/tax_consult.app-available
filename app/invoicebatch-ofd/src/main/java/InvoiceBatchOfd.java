import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import org.ofdrw.converter.export.PDFExporter;

/** Called only after the Python worker validates the complete OFD archive. */
public final class InvoiceBatchOfd {
    public static void main(String[] args) throws Exception {
        if (args.length != 2) throw new IllegalArgumentException("Expected input and output paths");
        System.setProperty("javax.xml.accessExternalDTD", "");
        System.setProperty("javax.xml.accessExternalSchema", "");
        System.setProperty("javax.xml.accessExternalStylesheet", "");
        Path input=Paths.get(args[0]), output=Paths.get(args[1]);
        if (!Files.isRegularFile(input) || Files.exists(output)) throw new IllegalArgumentException("Invalid input/output");
        try (PDFExporter exporter=new PDFExporter(input,output)) { exporter.export(); }
        if (!Files.isRegularFile(output) || Files.size(output)==0) throw new IllegalStateException("No PDF output");
        System.out.println("converted");
    }
}
