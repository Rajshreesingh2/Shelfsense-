# Storage design (Stage 0.5)

Fill in each answer in your own words before writing the write-ahead log.

## 1. When is a request committed?

A request is committed only after its record has been flushed to disk (step 2). The server replies "done" after that, never before.

Why: suppose the server said "done" first and the power failed before the flush. The customer would believe the sale was saved, but it would be gone. Flushing first means every "done" is a promise the engine can keep

## 2. What if the process crashes after the write but before the reply?

The customer's app gets no answer, so after a timeout it sends the same sale again with the same event ID. The restarted server reads its log, sees that event ID is already there, applies nothing and sends back the original result.

## 3. How is a torn final record told apart from corruption in the middle of the log?



## 4. How are an event and its idempotency result saved together?

Every record carries a checksum, which works like a stamp proving the record wasn't damaged. If the stamp doesn't match, the record is bad. What matters is what comes after the bad record.

Torn final record:   [ok] [ok] [ok] [half-written ... end of file]
Mid-log corruption:  [ok] [ok] [BAD] [ok] [ok]
Torn final record: the bad record is the very last thing in the file, with nothing valid after it. This is exactly what a crash during a write leaves behind. Discard it and carry on. It was never acknowledged, because the reply comes only after the flush, so the customer will simply retry.
Corruption in the middle: valid records come after the bad one. A crash can't cause that, because records are only added at the end, in order. Something else damaged the file, such as a disk fault or a bug. The engine refuses to start and reports where the damage is. Silently skipping the bad record could hide a lost sale and make every later total wrong.

## 5. How long are event IDs kept?
Version 1 keeps every event ID per shard in memory and rebuilds them from the log
on restart. Memory use is measured. Snapshots must store the IDs so that deleting
old log files does not lose them. A retention window is added only if needed, and
then clients offline for longer than the window must do a full resync.

## 6. What if the disk reports success but the data has not reached storage?
The engine calls fdatasync after each commit and flushes the directory after
creating or renaming files. If a flush fails, the engine stops and does not reply
"done". Hardware that lies about flushing cannot be fixed in software and is
documented as a limit. Tests use a fake file layer that can fail on command.

## 7. What if the disk is full?
New writes are rejected with a clear error and nothing is acknowledged unless it
was saved. A half-written record is discarded on recovery like a torn write.
Reads keep working. Free space is monitored and a warning is raised early.

## 8. When is an invoice number assigned?

## 8. When is an invoice number assigned?
When the single InvoiceIssued event is applied from the log. There is no separate
reservation step. The number is the shop's invoice counter at that point in log
order, so replay always gives the same numbers. A crash leaves either a valid
invoice with its number or nothing. Cancellations create credit notes in a separate
series instead of deleting invoices.
