NvDsPayload*
nvds_msg2p_generate(NvDsMsg2pCtx* ctx, NvDsEvent* events, guint size)
{
    gchar* message = NULL;
    size_t len = 0;
    NvDsPayload* payload = (NvDsPayload*)g_malloc0(sizeof(NvDsPayload));

    if (ctx->payloadType == NVDS_PAYLOAD_DEEPSTREAM) {
        // message = generate_event_message(ctx->privData, events->metadata);
        
        // generate event message custom
        message = generate_event_message_custom(ctx->privData, events->metadata);
        if (message) {
            len = strlen(message);
            // Remove '\0' character at the end of string and just copy the content.
            payload->payload = g_memdup(message, len);
            payload->payloadSize = len;
            g_free(message);
        }
    } else if (ctx->payloadType == NVDS_PAYLOAD_DEEPSTREAM_MINIMAL) {
        message = generate_event_message_minimal(ctx->privData, events, size);
        if (message) {
            len = strlen(message);
            // Remove '\0' character at the end of string and just copy the content.
            payload->payload = g_memdup(message, len);
            payload->payloadSize = len;
            g_free(message);
        }
    } else if (ctx->payloadType == NVDS_PAYLOAD_DEEPSTREAM_PROTOBUF) {
        message = generate_event_message_protobuf(ctx->privData, events, size, len);
        if (message) {
            payload->payload = g_memdup(message, len);
            payload->payloadSize = len;
            g_free(message);
        }
    } else if (ctx->payloadType == NVDS_PAYLOAD_CUSTOM) {
        payload->payload = (gpointer)g_strdup("CUSTOM Schema");
        payload->payloadSize = strlen((char*)payload->payload) + 1;
    } else
        payload->payload = NULL;

    return payload;
}