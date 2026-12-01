// Export the current 32-bit PS2 program's named functions, comments and call XREFs.
//@category PS2Recomp

import com.google.gson.stream.JsonWriter;
import ghidra.app.script.GhidraScript;
import ghidra.program.model.address.Address;
import ghidra.program.model.listing.Function;

import java.io.File;
import java.nio.charset.StandardCharsets;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.StandardCopyOption;
import java.util.TreeSet;

public class ExportRecompMetadata extends GhidraScript {
    @Override
    protected void run() throws Exception {
        if (currentProgram == null) {
            printerr("Open the analyzed SLES_538.57 program first.");
            return;
        }
        File output = askFile("Export PS2Recomp function metadata as JSON", "Export");
        Path destination = output.toPath().toAbsolutePath();
        Path temporary = Files.createTempFile(destination.getParent(), "recomp-metadata-", ".json");
        try {
            try (JsonWriter json = new JsonWriter(Files.newBufferedWriter(temporary, StandardCharsets.UTF_8))) {
                json.setIndent("  ");
                json.beginObject();
                json.name("program").value(currentProgram.getName());
                json.name("sha256").value(currentProgram.getExecutableSHA256());
                json.name("language").value(currentProgram.getLanguageID().getIdAsString());
                json.name("functions").beginObject();
                for (Function function : currentProgram.getFunctionManager().getFunctions(true)) {
                    monitor.checkCancelled();
                    if (!isGuestAddress(function.getEntryPoint())) {
                        continue;
                    }
                    json.name(toHex(function.getEntryPoint())).beginObject();
                    json.name("name").value(function.getName(true));
                    String comment = function.getComment();
                    if (comment != null && !comment.isBlank()) {
                        json.name("summary").value(comment);
                    }
                    var calls = new TreeSet<String>();
                    for (Function callee : function.getCalledFunctions(monitor)) {
                        if (!callee.isExternal() && isGuestAddress(callee.getEntryPoint())) {
                            calls.add(toHex(callee.getEntryPoint()));
                        }
                    }
                    json.name("calls").beginArray();
                    for (String callee : calls) {
                        json.value(callee);
                    }
                    json.endArray().endObject();
                }
                json.endObject().endObject();
            }
            monitor.checkCancelled();
            Files.move(temporary, destination, StandardCopyOption.REPLACE_EXISTING);
            println("Wrote " + destination);
        } finally {
            Files.deleteIfExists(temporary);
        }
    }

    private boolean isGuestAddress(Address address) {
        return address.getAddressSpace().equals(currentProgram.getAddressFactory().getDefaultAddressSpace())
            && 0 <= address.getOffset() && address.getOffset() <= 0xffffffffL;
    }

    private static String toHex(Address address) {
        return String.format("0x%08X", address.getOffset());
    }
}

