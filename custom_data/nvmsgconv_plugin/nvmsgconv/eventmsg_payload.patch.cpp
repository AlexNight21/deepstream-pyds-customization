// Create generate_event_message_custom function to generate custom event message payload in JSON format.

gchar* generate_event_message_custom (void *privData, NvDsEventMsgMeta *meta)
{
  JsonNode *rootNode;
  JsonObject *rootObj;
  JsonObject *objectObj;
  JsonObject *jobject;
  gchar *message;

  uuid_t msgId;
  gchar msgIdStr[37];

  uuid_generate_random (msgId);
  uuid_unparse_lower(msgId, msgIdStr);

  // root object
  rootObj = json_object_new ();
  json_object_set_string_member (rootObj, "messageid", msgIdStr);

  jobject = json_object_new ();
  if (meta->extMsgSize) {
    NvDsCustomObject *dsObj = (NvDsCustomObject *) meta->extMsg;
    if (dsObj) {
      json_object_set_string_member (jobject, "var1", dsObj->var1);
      json_object_set_string_member (jobject, "var2", dsObj->var2);
    }
  } else {
    // No custom object in meta data. Attach empty custom sub object.
    json_object_set_string_member (jobject, "var1", "");
    json_object_set_string_member (jobject, "var2", "");
  }
  json_object_set_object_member (rootObj, "data", jobject);

  rootNode = json_node_new (JSON_NODE_OBJECT);
  json_node_set_object (rootNode, rootObj);

  message = json_to_string (rootNode, TRUE);
  json_node_free (rootNode);
  json_object_unref (rootObj);

  return message;
}
