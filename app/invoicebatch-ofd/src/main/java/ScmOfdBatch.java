import java.io.BufferedOutputStream;
import java.nio.charset.StandardCharsets;
import java.nio.file.StandardOpenOption;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.Base64;
import java.util.List;
import java.util.concurrent.CompletionService;
import java.util.concurrent.ExecutorCompletionService;
import java.util.concurrent.ExecutorService;
import java.util.concurrent.Executors;
import org.ofdrw.converter.export.PDFExporter;
import org.ofdrw.reader.OFDReader;

/** One private job manifest prepared by the signed desktop application's OFD validator. */
public final class ScmOfdBatch {
    private static Path path(String encoded) {
        return Paths.get(new String(Base64.getDecoder().decode(encoded), StandardCharsets.UTF_8));
    }

    public static void main(String[] args) throws Exception {
        if (args.length != 2) throw new IllegalArgumentException("Expected job and parallelism");
        System.setProperty("javax.xml.accessExternalDTD", "");
        System.setProperty("javax.xml.accessExternalSchema", "");
        System.setProperty("javax.xml.accessExternalStylesheet", "");
        List<String> jobs = Files.readAllLines(Paths.get(args[0]), StandardCharsets.US_ASCII);
        if (jobs.isEmpty() || jobs.size() > 100) throw new IllegalArgumentException("Invalid job count");
        int workers = Math.min(Math.min(4, Runtime.getRuntime().availableProcessors()), Integer.parseInt(args[1]));
        ExecutorService pool = Executors.newFixedThreadPool(Math.min(jobs.size(), workers));
        CompletionService<Integer> completed = new ExecutorCompletionService<>(pool);
        try {
            for (int i = 0; i < jobs.size(); i++) {
                final int index = i;
                String[] fields = jobs.get(i).split("\\t", -1);
                if (fields.length != 2) throw new IllegalArgumentException("Invalid job");
                final Path input = path(fields[0]), output = path(fields[1]);
                completed.submit(() -> {
                    try {
                        if (!Files.isRegularFile(input) || Files.exists(output)) throw new IllegalArgumentException("Invalid paths");
                        try (OFDReader reader = new OFDReader(input);
                             BufferedOutputStream out = new BufferedOutputStream(Files.newOutputStream(
                                     output, StandardOpenOption.CREATE_NEW, StandardOpenOption.WRITE), 256 * 1024);
                             PDFExporter exporter = new PDFExporter(reader, out)) {
                            exporter.export();
                        }
                        if (!Files.isRegularFile(output) || Files.size(output) == 0) throw new IllegalStateException("Empty output");
                    } catch (Exception error) {
                        return -index - 1;
                    }
                    return index;
                });
            }
            for (int i = 0; i < jobs.size(); i++) {
                int done = completed.take().get();
                System.out.println(done >= 0 ? "{\"done\":" + done + "}" : "{\"failed\":" + (-done-1) + "}");
                System.out.flush();
                if (done < 0) throw new IllegalStateException("Conversion failed");
            }
        } finally {
            pool.shutdownNow();
        }
    }
}
