GRANT SELECT ON TABLE public."Components" TO anon, authenticated;

CREATE POLICY "Public can view components"
ON public."Components"
FOR SELECT
TO anon, authenticated
USING (true);